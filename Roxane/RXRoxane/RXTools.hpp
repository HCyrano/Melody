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

#ifndef RXTOOLS_HPP
#define RXTOOLS_HPP

#include <string>
#include <chrono>
#include <sstream>
#include <cmath>
#include <iomanip>
#include <random>
#include <algorithm>


#include <bit>
#include <cstdint>

#if defined(_MSC_VER) && !defined(__clang__)
    #include <intrin.h>
    #define RX_ALWAYS_INLINE __forceinline
    #define RX_LAMBDA_INLINE [[msvc::forceinline]]
#define RX_UNROLL_FULL
    #if defined(_M_ARM64)
        #define RX_PREFETCH(addr) __prefetch(addr)
    #else
        #include <xmmintrin.h>
        #define RX_PREFETCH(addr) _mm_prefetch((const char*)(addr), _MM_HINT_T0)
    #endif
#elif defined(__clang__)
    #define RX_ALWAYS_INLINE __attribute__((always_inline)) inline
    #define RX_LAMBDA_INLINE [[clang::always_inline]]
    #define RX_PREFETCH(addr) __builtin_prefetch(addr, 0, 3)
    #define RX_UNROLL_FULL _Pragma("clang loop unroll(full)")
#else
    #define RX_ALWAYS_INLINE __attribute__((always_inline)) inline
    #define RX_LAMBDA_INLINE [[gnu::always_inline]]
    #define RX_PREFETCH(addr) __builtin_prefetch(addr, 0, 3)
    #define RX_UNROLL_FULL _Pragma("GCC unroll 16")
#endif

#define RX_RESTRICT __restrict

static inline unsigned long long _bsrll(const unsigned long long Mask) {
    if (Mask == 0)
        return 0;
    return 63 - static_cast<unsigned long long>(std::countl_zero(Mask));
}


static inline std::string toHMS(double t) {
	
	std::ostringstream buffer;
	buffer.fill('0');
	
	buffer << std::setw(2) << static_cast<int>(t/(3600)) << ':';
	buffer << std::setw(2) << static_cast<int>(t/(60)) %(60) << ':';
	buffer << std::setw(2) << static_cast<int>(t) %(60) << '.';
	buffer << std::setw(2) << static_cast<int>(t*100)%100;
	
	return buffer.str();
}

// returns the current system time, measured in
// milliseconds.
static inline int get_system_time() {
    auto now = std::chrono::system_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch());
    return static_cast<int>(duration.count());
}

//random int [min ; max]
static inline int random_bounds(int min, int max)
{
    static std::mt19937 rng(
        static_cast<unsigned int>(
            std::chrono::high_resolution_clock::now().time_since_epoch().count()
        )
    );
    std::uniform_int_distribution<int> dist(min, max);
    return dist(rng);
}

// --- Sigmoïde lisse pour les transitions ---
static inline double sigmoid(double x, double x0, double k = 0.3)
{
    return 1.0 / (1.0 + std::exp(-k * (x - x0)));
}


static inline int even_floor(int x) {
    return (x < 0) ? (x + (x % 2)) : (x - (x % 2));
}

static inline int even_ceil(int x) {
    return (x < 0) ? (x - (x % 2)) : (x + (x % 2));
}

static inline int odd_floor(int x) {
    return (x % 2 != 0) ? x : (x - 1);
}

static inline int odd_ceil(int x) {
    return (x % 2 != 0) ? x : (x + 1);
}

// global window [s_alpha, s_beta]
// candidate window [raw_alpha, raw_beta]
// return window [alpha, beta]
static inline void endgame_odd_window(
    int s_alpha,
    int s_beta,
    int score,
    int raw_alpha,
    int raw_beta,
    int& alpha,
    int& beta
) {
    // 1. Clamp dans la fenêtre globale [s_alpha, s_beta]
    alpha = std::clamp(raw_alpha, s_alpha, s_beta - 1);
    beta  = std::clamp(raw_beta,  s_alpha + 1, s_beta);

    // 2. Clamp global et parité impaire (sauf -64 et 64)
    alpha = std::clamp(alpha, -64, 63);
    beta  = std::clamp(beta,  -63, 64);

    if (alpha != -64) {
        alpha = odd_floor(alpha);
    }
    if (beta != 64) {
        beta = odd_ceil(beta);
    }

    // 3. Garde anti-dégénérescence
    if (alpha >= beta) {
        if (score >= 0) {
            beta  = (s_beta == 64) ? 64 : odd_ceil(std::min(s_beta, 63));
            alpha = std::clamp(odd_floor(beta - 2), -64, beta - 1);
        } else {
            alpha = (s_alpha == -64) ? -64 : odd_floor(std::max(s_alpha, -63));
            beta  = std::clamp(odd_ceil(alpha + 2), alpha + 1, 64);
        }

        if (alpha >= beta) {
            alpha = beta - 1;
        }
    }
}

#endif
