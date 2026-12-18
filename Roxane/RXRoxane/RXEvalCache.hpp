/*
 * Copyright (C) 2026  Bruno Causse
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <array>
#include <atomic>
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <utility>
#include <vector>

#pragma once

#define STATS_CACHE

class RXEvalCache {
private:
    static constexpr uint64_t KEY_MASK = 0x00FFFFFFFFFFFFFFULL;
    static constexpr uint32_t SCORE_BITS = 8;

    static constexpr uint8_t EMPTY_SCORE_BITS = 0x80;
    static constexpr uint64_t EMPTY_ENTRY = EMPTY_SCORE_BITS;

    static constexpr int SCORE_MIN = -120;
    static constexpr int SCORE_MAX =  120;

    static constexpr std::size_t WAYS = 4;
    static constexpr uint32_t WAY_BITS = std::countr_zero(WAYS);

    // 32 bytes, aligned on 32 bytes.
    // Two buckets fit in one 64-byte cache line.
    struct alignas(32) Bucket {
        std::array<std::atomic<uint64_t>, WAYS> entries;

        Bucket() noexcept {
            for (auto& entry : entries) {
                entry.store(EMPTY_ENTRY, std::memory_order_relaxed);
            }
        }
    };

    std::vector<Bucket> table_;
    uint64_t mask_;

    // Compute bucket index and replacement way.
    [[nodiscard]]
    std::pair<std::size_t, std::size_t> location(uint64_t key) const noexcept {
        const uint64_t k = key & KEY_MASK;
        const std::size_t index      = static_cast<std::size_t>(k & mask_);
        const std::size_t victim_way = static_cast<std::size_t>(k >> (56 - WAY_BITS));
        return {index, victim_way};
    }
    
    // Pack 56-bit key and signed 8-bit score.
    [[nodiscard]]
    static uint64_t pack(uint64_t key, int8_t score) noexcept {
        assert(score >= SCORE_MIN && score <= SCORE_MAX);

        return ((key & KEY_MASK) << SCORE_BITS)
             | static_cast<uint8_t>(score);
    }

    // Decode score from a non-empty entry.
    [[nodiscard]]
    static int8_t unpack_score(uint64_t entry) noexcept {
        return std::bit_cast<int8_t>(static_cast<uint8_t>(entry));
    }

    // Probe all ways and return the replacement slot on miss.
    std::pair<std::optional<int8_t>, std::atomic<uint64_t>*>
    probe_for_store(uint64_t key) noexcept {
        const auto [index, victim_way] = location(key);

        Bucket& bucket = table_[index];
        const uint64_t key_masked = key & KEY_MASK;

        std::array<uint64_t, WAYS> entries{};

        for (std::size_t way = 0; way < WAYS; ++way) {
            entries[way] =
                bucket.entries[way].load(std::memory_order_relaxed);
        }

        uint32_t hit_ways = 0;
        uint32_t empty_ways = 0;

        for (std::size_t way = 0; way < WAYS; ++way) {
            const uint64_t entry = entries[way];

            const bool matches =
                ((entry >> SCORE_BITS) == key_masked) &&
                (static_cast<uint8_t>(entry) != EMPTY_SCORE_BITS);

            hit_ways |= (static_cast<uint32_t>(matches) << way);
            empty_ways |= (static_cast<uint32_t>(entry == EMPTY_ENTRY) << way);
        }

        if (hit_ways != 0) {
            const std::size_t way =
                static_cast<std::size_t>(std::countr_zero(hit_ways));

            return {unpack_score(entries[way]), &bucket.entries[way]};
        }

        const std::size_t way = (empty_ways != 0)
            ? static_cast<std::size_t>(std::countr_zero(empty_ways))
            : victim_way;

        return {std::nullopt, &bucket.entries[way]};
    }

public:
    // Create a cache of 2^size_log2 entries.
    explicit RXEvalCache(uint32_t size_log2)
        : table_(std::size_t{1} <<
                 (size_log2 > WAY_BITS ? size_log2 - WAY_BITS : 0)),
          mask_(static_cast<uint64_t>(table_.size() - 1)) {
        assert(size_log2 < std::numeric_limits<std::size_t>::digits);
    }

    // Return cached score or evaluate and store on miss.
    template <typename Fn>
    int8_t get_or_insert_with(uint64_t key, Fn&& evaluate) {
        auto [cached, slot] = probe_for_store(key);
        
#ifdef STATS_CACHE
        n_probes.fetch_add(1, std::memory_order_relaxed);
        if (cached) n_hits.fetch_add(1, std::memory_order_relaxed);
#endif


        if (cached.has_value()) {
            return *cached;
        }

        const int value = std::forward<Fn>(evaluate)();

        assert(value >= SCORE_MIN && value <= SCORE_MAX);

        const int8_t score = static_cast<int8_t>(value);

        slot->store(pack(key, score), std::memory_order_relaxed);

        return score;
    }

    // Prefetch bucket into L1 cache.
    void prefetch(uint64_t key) const noexcept {
        const auto [index, _] = location(key);

        const Bucket* addr = &table_[index];

#if defined(__GNUC__) || defined(__clang__)
        __builtin_prefetch(addr, 0, 3);
#else
        (void)addr;
#endif
    }

    // Clear all entries.
    void clear() noexcept {
        for (Bucket& bucket : table_) {
            for (auto& entry : bucket.entries) {
                entry.store(EMPTY_ENTRY, std::memory_order_relaxed);
            }
        }
    }
    
    // RXEvalCache.hpp (public)
#ifdef STATS_CACHE
        static inline std::atomic<uint64_t> n_probes{0};
        static inline std::atomic<uint64_t> n_hits{0};

        static void stats_reset() { n_probes = 0; n_hits = 0; }
        static double hit_rate() {
            const uint64_t p = n_probes.load();
            return p ? 100.0 * n_hits.load() / p : 0.0;
        }
#endif
    
    
};
