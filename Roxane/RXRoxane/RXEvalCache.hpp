/*
 * Copyright (C) 2026-27  Bruno Causse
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

#pragma once

#include <atomic>
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <utility>
#include <vector>

#include "RXTools.hpp"

//uniquement pour les statistiques de hits, pas en production
//#define STATS_CACHE

// Entry layout: bits 8-63 = upper 56 bits of the key, bits 0-7 = signed score.
// The 8 key bits that are not stored are covered by the bucket index.
// WAYS = 1 (direct-mapped), 2 or 4.
template <std::size_t WAYS>
class RXEvalCacheT {
    static_assert(WAYS == 1 || WAYS == 2 || WAYS == 4);

private:
    static constexpr uint32_t SCORE_BITS = 8;
    static constexpr uint64_t KEY_MASK = ~uint64_t{0xFF};
    static constexpr uint32_t WAY_BITS = std::countr_zero(WAYS);

    struct alignas(8 * WAYS) Bucket {
        std::atomic<uint64_t> entries[WAYS];
    };

    std::vector<Bucket> table_;
    uint64_t mask_;

public:
    // Create a cache of 2^size_log2 entries (at least 512 buckets).
    explicit RXEvalCacheT(uint32_t size_log2)
        : table_(std::size_t{1} << (size_log2 - WAY_BITS)),
          mask_(static_cast<uint64_t>(table_.size() - 1)) {
        assert(size_log2 > SCORE_BITS + WAY_BITS);
        assert(size_log2 < std::numeric_limits<std::size_t>::digits);
        clear();
    }

    // Return cached score or evaluate and store on miss.
    template <typename Fn>
    int8_t get_or_insert_with(uint64_t key, Fn&& evaluate) {
        std::atomic<uint64_t>* const entries = table_[key & mask_].entries;

#ifdef STATS_CACHE
        n_probes.fetch_add(1, std::memory_order_relaxed);
#endif

        for (std::size_t way = 0; way < WAYS; ++way) {
            const uint64_t entry = entries[way].load(std::memory_order_relaxed);

            if (((entry ^ key) & KEY_MASK) == 0) [[unlikely]] {
#ifdef STATS_CACHE
                n_hits.fetch_add(1, std::memory_order_relaxed);
#endif
                return static_cast<int8_t>(entry);
            }
        }

        const int value = std::forward<Fn>(evaluate)();
        assert(value >= -128 && value <= 127);
        const int8_t score = static_cast<int8_t>(value);

        // Replacement: top key bits, independent of the index.
        std::size_t way = 0;
        if constexpr (WAYS > 1) {
            way = static_cast<std::size_t>(key >> (64 - WAY_BITS));
        }

        entries[way].store((key & KEY_MASK) | static_cast<uint8_t>(score),
                           std::memory_order_relaxed);
        return score;
    }
    
    
    // Prefetch bucket into L1 cache.
    RX_ALWAYS_INLINE void prefetch(uint64_t key) const noexcept {
        RX_PREFETCH(&table_[key & mask_]);
    }
    
    // Clear all entries. An empty entry of bucket i holds ~i: its bits differ
    // from the index bits of every key mapped to bucket i, so it never matches
    // and needs no dedicated test when probing (requires >= 512 buckets).
    void clear() noexcept {
        for (std::size_t i = 0; i < table_.size(); ++i) {
            for (auto& entry : table_[i].entries) {
                entry.store(~static_cast<uint64_t>(i), std::memory_order_relaxed);
            }
        }
    }

#ifdef STATS_CACHE
    // Per instance, so that several caches can be measured separately.
    std::atomic<uint64_t> n_probes{0};
    std::atomic<uint64_t> n_hits{0};

    void stats_reset() { n_probes = 0; n_hits = 0; }
    double hit_rate() const {
        const uint64_t p = n_probes.load();
        return p ? 100.0 * n_hits.load() / p : 0.0;
    }
#endif
};

// Default eval cache: direct-mapped (1 way), the fastest in benchmarks.
// Use RXEvalCacheT<2> or RXEvalCacheT<4> for a set-associative cache
// (fewer conflicts, slower probe). Total size is the same in all cases.
using RXEvalCache = RXEvalCacheT<1>;

