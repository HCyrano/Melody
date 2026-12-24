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

#ifndef RXBBPATTERN_HPP
#define RXBBPATTERN_HPP

#include <algorithm> //std::min
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>

#include "RXTools.hpp"
#include "RXConstantes.hpp"
#include "RXBitBoard.hpp"
#include "RXPattern.hpp"
#include "RXEvaluation.hpp"

#ifdef  ARCH_ARM_NEON
    #include <arm_neon.h>
#elifdef ARCH_X86_AVX2
    #if defined(_MSC_VER)
        // Windows avec MSVC ou Clang-cl
        #include <intrin.h>
    #else
       // Linux, macOS, ou Windows avec MinGW (GCC/Clang)
        #include <x86intrin.h>
    #endif
#endif


class RXBBPatterns {
    
    void set_BLACK(const int pos);
    void set_WHITE(const int pos);
    
    // move functions
    typedef void (RXBBPatterns::*type_update_patterns)(RXMove& move) const;
    
#define func(pos) \
    void update_patterns_BLACK_##pos(RXMove& move) const; \
    void update_patterns_WHITE_##pos(RXMove& move) const
    
    func(A1); func(B1); func(C1); func(D1); func(E1); func(F1); func(G1); func(H1);
    func(A2); func(B2); func(C2); func(D2); func(E2); func(F2); func(G2); func(H2);
    func(A3); func(B3); func(C3); func(D3); func(E3); func(F3); func(G3); func(H3);
    func(A4); func(B4); func(C4); func(D4); func(E4); func(F4); func(G4); func(H4);
    func(A5); func(B5); func(C5); func(D5); func(E5); func(F5); func(G5); func(H5);
    func(A6); func(B6); func(C6); func(D6); func(E6); func(F6); func(G6); func(H6);
    func(A7); func(B7); func(C7); func(D7); func(E7); func(F7); func(G7); func(H7);
    func(A8); func(B8); func(C8); func(D8); func(E8); func(F8); func(G8); func(H8);
    
#undef func
    
    static type_update_patterns const update_patterns[][2];
    
    alignas(64) static int PATT_W[64][56];     // poids de set_WHITE, par case
    void patterns_update_simd(RXMove& move) const;
    

    public :

    RXBitBoard board;
    RXPattern* pattern;
#ifdef USE_EVALCACHE
    RXEvalCache* eval_cache = nullptr;   // cache du thread, jamais copié
#endif
    
    RXBBPatterns();
    
    //constructeur par copie
    RXBBPatterns(const RXBBPatterns& src);
    
    RXBBPatterns& operator=(const RXBBPatterns& src);
    
    ~RXBBPatterns();
    
    static void init_patt_w();
    
    void build(const std::string& init);
    
    void do_move(RXMove& move);
    void undo_move(const RXMove& move);
    
    
    
    
    inline void patterns_update(RXMove& move) const;

    
    void reset();
    
    unsigned long long get_n_nodes() const { return board.get_n_nodes(); }
    int get_n_empty() const { return board.n_empty; }
    
    int final_score() const;
    template <const bool UseFM = true>
    int get_score() const;
    template <const bool UseFM = true>
    int get_score(const RXMove& move) const;
    template <const bool UseFM = true>
    int get_score_leaf(RXMove& move) const;
        
    /* DEBUG */
    friend std::ostream& operator<<(std::ostream& os, RXBBPatterns& sBoard);
    
#ifdef STATS_FM
    
    static inline std::atomic<long long> count_with_FM;
    static inline std::atomic<long long> count_without_FM;
    
    static void init_stats() {
        count_with_FM.store(0, std::memory_order_relaxed);
        count_without_FM.store(0, std::memory_order_relaxed);
    }
    
    static void print_stats() {
        long long fm = count_with_FM.load();
        long long no_fm = count_without_FM.load();
        double ratio = (fm + no_fm > 0) ? (double)fm / (fm + no_fm) * 100.0 : 0;
        
        printf("Utilisation FM: %lld | Sans FM: %lld | Ratio FM: %.2f%%\n", fm, no_fm, ratio);
    }
#endif
    
};

RX_ALWAYS_INLINE RXBBPatterns& RXBBPatterns::operator=(const RXBBPatterns& src) {

    // Optimization: Skip self-assignment check to avoid branch misprediction.
    // Safe because 'pattern' pointers are stable (allocated at startup,
    // never reassigned or deleted during search).
//    if(this != &src) {
    
        board = src.board;
    
        *pattern = *(src.pattern); //copy

//    }
    
    return *this;
}

RX_ALWAYS_INLINE void RXBBPatterns::patterns_update(RXMove& move) const {
#if defined(CHECK_SIMD_PATTERNS)
    (this->*RXBBPatterns::update_patterns[move.position][board.player])(move);
    const RXPattern ref = *move.pattern;
    patterns_update_simd(move);
    for (unsigned int i = 0; i < RXPattern::N_PATTERNS; ++i)
        if (ref.patt[i] != move.pattern->patt[i]) {
            std::fprintf(stderr, "PATTERN %u : case %d joueur %d\n", i, int(move.position), int(board.player));
            std::abort();
        }
#elif defined(USE_SIMD_PATTERNS)
    patterns_update_simd(move);
#else
    (this->*RXBBPatterns::update_patterns[move.position][board.player])(move);
#endif
}


RX_ALWAYS_INLINE void RXBBPatterns::do_move(RXMove& move) {
    board.do_move(move);
    move.undo_pattern = pattern;
    pattern = move.pattern;
}

RX_ALWAYS_INLINE void RXBBPatterns::undo_move(const RXMove& move) {
    pattern = move.undo_pattern;
    board.undo_move(move);
}

//track bug HASH 24/01/2025
inline int RXBBPatterns::final_score() const {
    int score = board.final_score();
    if(score<0)
        return (-MAX_SCORE+1) + (score + 64);
    return (MAX_SCORE-1) + (score-64);
}

// =============================================================================
// Refactored get_score() and get_score(RXMove&).
// The shared logic is encapsulated within acc_score(), which is called by both variants.
// =============================================================================

// -----------------------------------------------------------------------------
// Evaluates the board score using a hybrid Linear + Factorization Machine model.
// Called with precalculated mobilities
// -----------------------------------------------------------------------------
template <const bool UseFM = true,
          int FM_STAGE_MIN  = 9,
          int FM_STAGE_MAX  = 55,
          int FM_STAGE_SWAP = 33,
          unsigned int MOB_MAX = 23>
inline int acc_score(const int   stage,
                     const int   color,
                     const int*  RX_RESTRICT p,
                     const auto& tab_eval,
                     const unsigned long long P,
                     const unsigned long long O
                     )
{
    using enum RXEvaluation::Feature;
        
    // -------------------------------------------------------------------------
    // Precomputed Mobility
    // -------------------------------------------------------------------------

    const unsigned long long filled = P | O;


    RXBitBoard::Mobility mob  = RXBitBoard::dual_count_legal_moves(P, O);
    unsigned int mob_Player   = std::min(MOB_MAX, mob.player);
    unsigned int mob_Opponent = std::min(MOB_MAX, mob.opponent);


    
    // -------------------------------------------------------------------------
    // Precomputed indices (Calculated once, reused by both linear and FM stages)
    // -------------------------------------------------------------------------
    
    const unsigned long long maskA = filled & 0x8142000000000000ULL;
    const unsigned long long maskB = filled & 0x0102000000000201ULL;
    const unsigned long long maskC = filled & 0x0000000000004281ULL;
    const unsigned long long maskD = filled & 0x8040000000004080ULL;
        
    
    const int mask = color >> 31;   // 0x00000000 si color=+1, 0xFFFFFFFF si color=-1
    
    // ── Calcul SIMD des 50 indices : cp[i] = (patt[i] ^ mask) - mask ─────────
    // patt[50..63] = padding : on peut traiter 56 valeurs
    alignas(64) int cp_buf[56];
    
#ifdef ARCH_ARM_NEON
    
    const int32x4_t vmask4 = vdupq_n_s32(mask);
    for (unsigned int i = 0; i < RXPattern::N_PATTERNS; i += 4)
        vst1q_s32(cp_buf + i, vsubq_s32(veorq_s32(vld1q_s32(p + i), vmask4), vmask4));
    
#elifdef ARCH_X86_AVX2
    
    const __m256i vmask8 = _mm256_set1_epi32(mask);
    for (unsigned int i = 0; i < RXPattern::N_PATTERNS; i += 8) {
        const __m256i v = _mm256_loadu_si256((const __m256i*)(p + i));
        _mm256_store_si256((__m256i*)(cp_buf + i), _mm256_sub_epi32(_mm256_xor_si256(v, vmask8), vmask8));
    }
    
#else
    
    //version scalaire inutilisée, conservée pour la comprehension
    for (unsigned int i = 0; i < RXPattern::N_PATTERNS; ++i)
        cp_buf[i] = (p[i] ^ mask) - mask;
    
#endif
    
    // volatile : empêche le compilateur de remplacer la relecture par 50 extractions
    // de registres SIMD (pas assez de registres generaux sur x86, tout deborde en pile)
    const int* volatile cp_ptr = cp_buf;
    const int* const cp = cp_ptr;
    
    const int cpA = maskA ? cp[14] : cp[18];
    const int cpB = maskB ? cp[15] : cp[19];
    const int cpC = maskC ? cp[16] : cp[20];
    const int cpD = maskD ? cp[17] : cp[21];
    
    
    // -------------------------------------------------------------------------
    // Linear Evaluation: Standard weight accumulation for mobility and patterns
    // -------------------------------------------------------------------------
    // Avec FM, les poids lineaires sont deja dans Vec_short::c
    bool use_fm = false;
#ifdef FACT_MACH
    if constexpr (UseFM)
        use_fm = stage > FM_STAGE_MIN && stage < FM_STAGE_MAX;
#endif

    int eval = 0;

    if (!use_fm) {
        
        const short* RX_RESTRICT const mob_P  = tab_eval[MOB_P];
        const short* RX_RESTRICT const mob_O  = tab_eval[MOB_O];
        const short* RX_RESTRICT const diag5  = tab_eval[DIAG5];
        const short* RX_RESTRICT const diag6  = tab_eval[DIAG6];
        const short* RX_RESTRICT const diag7  = tab_eval[DIAG7];
        const short* RX_RESTRICT const diag8  = tab_eval[DIAG8];
        const short* RX_RESTRICT const edge1  = tab_eval[EDGE1];
        const short* RX_RESTRICT const edge2  = tab_eval[EDGE2];
        const short* RX_RESTRICT const edge3  = tab_eval[EDGE3];
        const short* RX_RESTRICT const edge4  = tab_eval[EDGE4];
        const short* RX_RESTRICT const hv2    = tab_eval[HV2];
        const short* RX_RESTRICT const hv3    = tab_eval[HV3];
        const short* RX_RESTRICT const hv4    = tab_eval[HV4];
        const short* RX_RESTRICT const corner = tab_eval[CORNER];

        // Selection of branch-friendly table
        const short* RX_RESTRICT const edgeA = maskA? edge1 : edge2;
        const short* RX_RESTRICT const edgeB = maskB? edge1 : edge2;
        const short* RX_RESTRICT const edgeC = maskC? edge1 : edge2;
        const short* RX_RESTRICT const edgeD = maskD? edge1 : edge2;

        eval  = mob_P[mob_Player];
        eval += mob_O[mob_Opponent];
        
        eval += diag5[cp[0]]  + diag5[cp[1]]  + diag5[cp[2]]  + diag5[cp[3]];
        eval += diag6[cp[4]]  + diag6[cp[5]]  + diag6[cp[6]]  + diag6[cp[7]];
        eval += diag7[cp[8]]  + diag7[cp[9]]  + diag7[cp[10]] + diag7[cp[11]];
        eval += diag8[cp[12]] + diag8[cp[13]];
        
        eval += edgeA[cpA] + edgeB[cpB] + edgeC[cpC] + edgeD[cpD];
        
        eval += edge3[cp[22]] + edge3[cp[23]] + edge3[cp[24]] + edge3[cp[25]];
        eval += edge4[cp[26]] + edge4[cp[27]] + edge4[cp[28]] + edge4[cp[29]]
        + edge4[cp[30]] + edge4[cp[31]] + edge4[cp[32]] + edge4[cp[33]];
        
        eval += hv2[cp[34]] + hv2[cp[35]] + hv2[cp[36]] + hv2[cp[37]];
        eval += hv3[cp[38]] + hv3[cp[39]] + hv3[cp[40]] + hv3[cp[41]];
        eval += hv4[cp[42]] + hv4[cp[43]] + hv4[cp[44]] + hv4[cp[45]];
        
        eval += corner[cp[46]] + corner[cp[47]] + corner[cp[48]] + corner[cp[49]];
        
    }
    
    
    // -------------------------------------------------------------------------
    // FM Correction: Captures non-linear interactions between features
    // -------------------------------------------------------------------------
    
#ifdef FACT_MACH
    
    if constexpr (UseFM) {
        
        if (use_fm) {
            
            const int id = RXEvaluation::FM_ID[stage];
            const int slot = stage - RXEvaluation::FM_FIRST[id];
            
            eval += RXEvaluation::eval_w0[stage];
            
#ifdef ARCH_ARM_NEON
                         
            // RANK=16 : somme des vecteurs latents en int16 (bornes garanties par la conception des V)
            // Σ_i (‖v_i‖² - 512*poids linéaire) accumulé en scalaire (précalculé au chargement)
            int16x8_t sum_lo = vdupq_n_s16(0);   // lanes 0..7
            int16x8_t sum_hi = vdupq_n_s16(0);   // lanes 8..15
            
            int sum_norm2 = 0;
            
            auto acc = [&] RX_LAMBDA_INLINE (const Vec_short* RX_RESTRICT V, int idx) {
                const Vec_short& v_ref = V[idx];
                
                sum_lo = vaddq_s16(sum_lo, vld1q_s16(v_ref.data    ));
                sum_hi = vaddq_s16(sum_hi, vld1q_s16(v_ref.data + 8));
                
                sum_norm2 -= v_ref.c[slot];
                
            };
            
#elifdef ARCH_X86_AVX2

            // RANK=16 : somme des vecteurs latents en int16 (bornes garanties par la conception des V)
            // Σ_i (‖v_i‖² - 512*poids linéaire) accumulé en scalaire (précalculé au chargement)
            __m256i sum = _mm256_setzero_si256();   // 16 × int16 : Σ x_i
            int sum_norm2 = 0;                      // Σ_i (‖v_i‖² - 512*poids linéaire)

            auto acc = [&] RX_LAMBDA_INLINE (const Vec_short* RX_RESTRICT V, int idx) {
                const Vec_short& v_ref = V[idx];
                sum = _mm256_add_epi16(sum, _mm256_loadu_si256((const __m256i*)v_ref.data));
                sum_norm2 -= v_ref.c[slot];
            };
            
#else
            //version scalaire inutilisée, conservée pour la comprehension
            int sum_vx[RANK] = {};   // Σ_i x_ir, par composante r (int32)
            int sum_norm2    = 0;    // Σ_i (‖v_i‖² - 512*poids linéaire)

            auto acc = [&](const Vec_short* V, int idx) RX_LAMBDA_INLINE {
                const Vec_short& vec = V[idx];
                for (unsigned int r = 0; r < RANK; ++r)
                    sum_vx[r] += vec.data[r];
                sum_norm2 -= vec.c[slot];
            };

#endif  // __ARM_NEON
            
            const Vec_short* const& vMob_P  = RXEvaluation::gVMob_P[id];
            const Vec_short* const& vMob_O  = RXEvaluation::gVMob_O[id];
            const Vec_short* const& vDiag5  = RXEvaluation::gVDiag5[id];
            const Vec_short* const& vDiag6  = RXEvaluation::gVDiag6[id];
            const Vec_short* const& vDiag7  = RXEvaluation::gVDiag7[id];
            const Vec_short* const& vDiag8  = RXEvaluation::gVDiag8[id];
            const Vec_short* const& vEdge1  = RXEvaluation::gVEdge1[id];
            const Vec_short* const& vEdge2  = RXEvaluation::gVEdge2[id];
            const Vec_short* const& vEdge3  = RXEvaluation::gVEdge3[id];
            const Vec_short* const& vEdge4  = RXEvaluation::gVEdge4[id];
            const Vec_short* const& vHv2    = RXEvaluation::gVHv2[id];
            const Vec_short* const& vHv3    = RXEvaluation::gVHv3[id];
            const Vec_short* const& vHv4    = RXEvaluation::gVHv4[id];
            const Vec_short* const& vCorner = RXEvaluation::gVCorner[id];
            
            
            // Selection of branch-friendly table
            const Vec_short* RX_RESTRICT const vEdgeA = maskA ? vEdge1 : vEdge2;
            const Vec_short* RX_RESTRICT const vEdgeB = maskB ? vEdge1 : vEdge2;
            const Vec_short* RX_RESTRICT const vEdgeC = maskC ? vEdge1 : vEdge2;
            const Vec_short* RX_RESTRICT const vEdgeD = maskD ? vEdge1 : vEdge2;
            
            
            // mobilités
            acc(vMob_P, mob_Player);
            acc(vMob_O, mob_Opponent);
            
            acc(vDiag5, cp[0]);  acc(vDiag5, cp[1]);  acc(vDiag5, cp[2]);  acc(vDiag5, cp[3]);
            acc(vDiag6, cp[4]);  acc(vDiag6, cp[5]);  acc(vDiag6, cp[6]);  acc(vDiag6, cp[7]);
            acc(vDiag7, cp[8]);  acc(vDiag7, cp[9]);  acc(vDiag7, cp[10]); acc(vDiag7, cp[11]);
            acc(vDiag8, cp[12]); acc(vDiag8, cp[13]);
            acc(vHv2,   cp[34]); acc(vHv2,   cp[35]); acc(vHv2,   cp[36]); acc(vHv2,   cp[37]);
            acc(vHv3,   cp[38]); acc(vHv3,   cp[39]); acc(vHv3,   cp[40]); acc(vHv3,   cp[41]);
            acc(vHv4,   cp[42]); acc(vHv4,   cp[43]); acc(vHv4,   cp[44]); acc(vHv4,   cp[45]);
            
            acc(vEdgeA,  cpA); acc(vEdgeB,  cpB); acc(vEdgeC,  cpC); acc(vEdgeD,  cpD);
            
            acc(vEdge3, cp[22]); acc(vEdge3, cp[23]); acc(vEdge3, cp[24]); acc(vEdge3, cp[25]);
            acc(vEdge4, cp[26]); acc(vEdge4, cp[27]); acc(vEdge4, cp[28]); acc(vEdge4, cp[29]);
            acc(vEdge4, cp[30]); acc(vEdge4, cp[31]); acc(vEdge4, cp[32]); acc(vEdge4, cp[33]);
            
            acc(vCorner,cp[46]); acc(vCorner,cp[47]); acc(vCorner,cp[48]); acc(vCorner,cp[49]);
            
            
#ifdef ARCH_ARM_NEON
            

            // widening multiply-accumulate depuis int16 (sum est encore int16x8_t)
            // vmlal_s16 : res += (int16 * int16) avec widening automatique
            // Optimisation : vmlal_high_s16 évite les vget_high
            int32x4_t r = vmull_s16(vget_low_s16(sum_lo), vget_low_s16(sum_lo));
            r = vmlal_high_s16(r, sum_lo, sum_lo);
            r = vmlal_s16(r, vget_low_s16(sum_hi), vget_low_s16(sum_hi));
            r = vmlal_high_s16(r, sum_hi, sum_hi);
            int fm_interaction = vaddvq_s32(r) - sum_norm2;
            
#elifdef ARCH_X86_AVX2
            
            // sq[i] = sum[2i]² + sum[2i+1]²  (8 × int32)
            __m256i sq = _mm256_madd_epi16(sum, sum);

            // réduction horizontale
            __m128i r = _mm_add_epi32(_mm256_castsi256_si128(sq),
                                      _mm256_extracti128_si256(sq, 1));
            r = _mm_add_epi32(r, _mm_shuffle_epi32(r, 0x4E));
            r = _mm_add_epi32(r, _mm_shuffle_epi32(r, 0xB1));

            int fm_interaction = _mm_cvtsi128_si32(r) - sum_norm2;
#else
            //version scalaire inutilisée, conservée pour la comprehension
            int fm_interaction = -sum_norm2;
            for (unsigned int r = 0; r < RANK; ++r)
                fm_interaction += sum_vx[r] * sum_vx[r];
#endif
            
            //eval += ((fm_interaction/2)+128) / 256;
            eval += (fm_interaction + 256 - ((fm_interaction>>31) & 512)) / 512;

        }
    }
#endif  // FACT_MACH
        
    // Version la plus rapide — un seul ASR sur ARM
    eval = (eval + 128 - ((eval >> 31) & 256)) / 256;
    return std::clamp(eval, -127,127);
    
}

// -----------------------------------------------------------------------------
//  get_score() — position courante
// -----------------------------------------------------------------------------
template <const bool UseFM>
inline int RXBBPatterns::get_score() const
{

#ifdef STATS_FM
    
    if constexpr (UseFM) {
        count_with_FM.fetch_add(1, std::memory_order_relaxed);
    } else {
        count_without_FM.fetch_add(1, std::memory_order_relaxed);
    }
    
#endif
    
    const int stage = 60 - board.n_empty;
    const int color = 1 - 2 * board.player;
    
    const unsigned long long P = board.discs[board.player];
    const unsigned long long O = board.discs[board.player^1];


#ifdef USE_EVALCACHE
    if constexpr (UseFM) {
        
        if(eval_cache) {
            
            const unsigned long long key = RXBitBoard::hashcode(P, O);
            
            return eval_cache->get_or_insert_with(
                                                  key,
                                                  [&]() {
                                                      return acc_score<UseFM>(stage, color, pattern->patt,
                                                                              RXEvaluation::eval_w[stage],
                                                                              P, O);
                                                  }
                                                  );
        }
    }
#endif
    
    return acc_score<UseFM>(stage, color, pattern->patt,
                          RXEvaluation::eval_w[stage],
                          P, O);

}


// -----------------------------------------------------------------------------
//  get_score(RXMove&) — après un coup candidat
// -----------------------------------------------------------------------------
template <const bool UseFM>
inline int RXBBPatterns::get_score(const RXMove& move) const
{
    
#ifdef STATS_FM
    
    if constexpr (UseFM) {
        count_with_FM.fetch_add(1, std::memory_order_relaxed);
    } else {
        count_without_FM.fetch_add(1, std::memory_order_relaxed);
    }
    
#endif

    const int stage = 61 - board.n_empty;
    const int color = 2 * board.player - 1;
    
    const unsigned long long P   = board.discs[board.player ^ 1] ^ move.flipped;
    const unsigned long long O = (board.discs[board.player] ^ move.flipped) | move.square;
    

#ifdef USE_EVALCACHE
    if constexpr (UseFM) {
        
        if(eval_cache) {
            
            const unsigned long long key = RXBitBoard::hashcode(P, O);
            
            return eval_cache->get_or_insert_with(
                                                  key,
                                                  [&]() {
                                                      return acc_score<UseFM>(stage, color, move.pattern->patt,
                                                                              RXEvaluation::eval_w[stage],
                                                                              P, O);
                                                  }
                                                  );
        }
    }
#endif
    
    return acc_score<UseFM>(stage, color, move.pattern->patt,
                            RXEvaluation::eval_w[stage],
                            P, O);
    
}

// -----------------------------------------------------------------------------
//  get_score_leaf(RXMove&) — dernier pli : patterns calculés seulement si besoin
//  ATTENTION : move.pattern n'est pas à jour si le score vient du cache.
//  Ne jamais faire do_move(move) après cet appel.
// -----------------------------------------------------------------------------
template <const bool UseFM>
RX_ALWAYS_INLINE int RXBBPatterns::get_score_leaf(RXMove& move) const
{
#ifdef USE_EVALCACHE
    if constexpr (UseFM) {

        if (eval_cache) {

            const unsigned long long P = board.discs[board.player ^ 1] ^ move.flipped;
            const unsigned long long O = (board.discs[board.player] ^ move.flipped) | move.square;

            return eval_cache->get_or_insert_with(
                RXBitBoard::hashcode(P, O),
                [&]() {
                    patterns_update(move);          // seulement si absent du cache
                    return acc_score<UseFM>(61 - board.n_empty,
                                            2 * board.player - 1,
                                            move.pattern->patt,
                                            RXEvaluation::eval_w[61 - board.n_empty],
                                            P, O);
                });
        }
    }
#endif

    // Sans cache ou sans FM : comme avant
    patterns_update(move);
    return get_score<UseFM>(move);
}


#endif
