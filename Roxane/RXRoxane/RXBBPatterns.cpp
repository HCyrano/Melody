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

#include <string>
#include <iomanip>
#include <bit>

#include "RXBBPatterns.hpp"



std::ostream& operator<<(std::ostream& os, RXBBPatterns& sBoard) {
    
    os << sBoard.board << "Evaluation : " << std::setprecision(6) << static_cast<float>(sBoard.get_score()) << std::endl;
    
    return os;
    
}


RXBBPatterns::RXBBPatterns(): pattern(new RXPattern()) {
    
    set_disc(D4, WHITE);
    set_disc(E4, BLACK);
    set_disc(D5, BLACK);
    set_disc(E5, WHITE);
}

RXBBPatterns::RXBBPatterns(const RXBBPatterns& src) : board(src.board), pattern(new RXPattern()) {
    
    
    *pattern = *(src.pattern); //copy
    
}

RXBBPatterns::~RXBBPatterns() {
    delete pattern;
}



void RXBBPatterns::reset() {
    
    board.reset();
    
    pattern->clear();
    
    set_disc(D4, WHITE);
    set_disc(E4, BLACK);
    set_disc(D5, BLACK);
    set_disc(E5, WHITE);
}

void RXBBPatterns::build(const std::string& init) {
    
    board.build(init);
    
    pattern->clear();
    
    for(int square = H8; square <= A1; square++) {
        
        unsigned long long pos = 0x1ULL<<square;
        
        if(board.discs[BLACK] & pos)
            set_disc(square, BLACK);
        else if(board.discs[WHITE] & pos)
            set_disc(square, WHITE);
    }
}


void RXBBPatterns::set_disc(const int pos, const int color) {
    
    RXPattern& p = *pattern;
    const int s = (color == WHITE) ? 1 : -1;
    
    switch(pos) {
            
        case A1: p.set_disc_A1(s); break;
        case B1: p.set_disc_B1(s); break;
        case C1: p.set_disc_C1(s); break;
        case D1: p.set_disc_D1(s); break;
        case E1: p.set_disc_E1(s); break;
        case F1: p.set_disc_F1(s); break;
        case G1: p.set_disc_G1(s); break;
        case H1: p.set_disc_H1(s); break;
        case A2: p.set_disc_A2(s); break;
        case B2: p.set_disc_B2(s); break;
        case C2: p.set_disc_C2(s); break;
        case D2: p.set_disc_D2(s); break;
        case E2: p.set_disc_E2(s); break;
        case F2: p.set_disc_F2(s); break;
        case G2: p.set_disc_G2(s); break;
        case H2: p.set_disc_H2(s); break;
        case A3: p.set_disc_A3(s); break;
        case B3: p.set_disc_B3(s); break;
        case C3: p.set_disc_C3(s); break;
        case D3: p.set_disc_D3(s); break;
        case E3: p.set_disc_E3(s); break;
        case F3: p.set_disc_F3(s); break;
        case G3: p.set_disc_G3(s); break;
        case H3: p.set_disc_H3(s); break;
        case A4: p.set_disc_A4(s); break;
        case B4: p.set_disc_B4(s); break;
        case C4: p.set_disc_C4(s); break;
        case D4: p.set_disc_D4(s); break;
        case E4: p.set_disc_E4(s); break;
        case F4: p.set_disc_F4(s); break;
        case G4: p.set_disc_G4(s); break;
        case H4: p.set_disc_H4(s); break;
        case A5: p.set_disc_A5(s); break;
        case B5: p.set_disc_B5(s); break;
        case C5: p.set_disc_C5(s); break;
        case D5: p.set_disc_D5(s); break;
        case E5: p.set_disc_E5(s); break;
        case F5: p.set_disc_F5(s); break;
        case G5: p.set_disc_G5(s); break;
        case H5: p.set_disc_H5(s); break;
        case A6: p.set_disc_A6(s); break;
        case B6: p.set_disc_B6(s); break;
        case C6: p.set_disc_C6(s); break;
        case D6: p.set_disc_D6(s); break;
        case E6: p.set_disc_E6(s); break;
        case F6: p.set_disc_F6(s); break;
        case G6: p.set_disc_G6(s); break;
        case H6: p.set_disc_H6(s); break;
        case A7: p.set_disc_A7(s); break;
        case B7: p.set_disc_B7(s); break;
        case C7: p.set_disc_C7(s); break;
        case D7: p.set_disc_D7(s); break;
        case E7: p.set_disc_E7(s); break;
        case F7: p.set_disc_F7(s); break;
        case G7: p.set_disc_G7(s); break;
        case H7: p.set_disc_H7(s); break;
        case A8: p.set_disc_A8(s); break;
        case B8: p.set_disc_B8(s); break;
        case C8: p.set_disc_C8(s); break;
        case D8: p.set_disc_D8(s); break;
        case E8: p.set_disc_E8(s); break;
        case F8: p.set_disc_F8(s); break;
        case G8: p.set_disc_G8(s); break;
        case H8: p.set_disc_H8(s); break;
            
    }
}


alignas(64) int RXBBPatterns::PATT_W[64][56];

// ─────────────────────────────────────────────────────────────────────────────
// Remplit PATT_W[case][i] = poids de la case dans le pattern i (0 si absente).
// Méthode : un seul pion blanc sur un plateau vide => indice i = poids cherché.
// À appeler une fois au démarrage, avant toute recherche.
// ─────────────────────────────────────────────────────────────────────────────
void RXBBPatterns::init_patt_w() {
    RXBBPatterns tmp;
    for (int sq = 0; sq < 64; ++sq) {
        tmp.pattern->clear();
        tmp.set_disc(sq, WHITE);
        for (unsigned int i = 0; i < RXPattern::N_PATTERNS; ++i)
            PATT_W[sq][i] = tmp.pattern->patt[i];
    }
}

// ─────────────────────────────────────────────────────────────────────────
// mise a jour des indice
// PATT_W[case][i] = poids de la case dans le pattern i (0 si absente)
//
// nouvel indice = ancien ± (poids case jouée + 2 × Σ poids pions retournés)
//                 + si WHITE joue, - si BLACK joue
// ─────────────────────────────────────────────────────────────────────────
void RXBBPatterns::patterns_update_simd(RXMove& move) const {

    const int* const w   = PATT_W[move.position];
    const int* const in  = pattern->patt;
    int* const       out = move.pattern->patt;
    const int sign = (board.player == BLACK) ? -1 : 0;

#ifdef ARCH_ARM_NEON
    
    // ─────────────────────────────────────────────────────────────────────────
    // 50 indices (int) => 13 registres de 4 int (52, dont 2 de remplissage)
    // ─────────────────────────────────────────────────────────────────────────

    
    // accumulateur a 0
    int32x4_t s[13];
    #pragma clang loop unroll(full)
    for (int k = 0; k < 13; ++k) s[k] = vdupq_n_s32(0);

    // ── 2. s = Σ poids des pions retournés ───────────────────────────────────
    // un tour par pion : countr_zero donne sa case, f &= f - 1 le retire
    for (unsigned long long f = move.flipped; f; f &= f - 1) {
        const int* const e = PATT_W[std::countr_zero(f)];
        #pragma clang loop unroll(full)
        for (int k = 0; k < 13; ++k) s[k] = vaddq_s32(s[k], vld1q_s32(e + 4*k));
    }

    // ── 3. Variation, signe du joueur, écriture ──────────────────────────────
    // d = poids case jouée + 2 × s     (<< 1 équivaut à × 2)
    // (d ^ m) - m :  m =  0 (WHITE) => d
    //                m = -1 (BLACK) => -d, sans branchement
    // out = in + d : le pattern du parent reste intact, undo = simple pointeur
    const int32x4_t m = vdupq_n_s32(sign);
    #pragma clang loop unroll(full)
    for (int k = 0; k < 13; ++k) {
        int32x4_t d = vaddq_s32(vld1q_s32(w + 4*k), vshlq_n_s32(s[k], 1));
        d = vsubq_s32(veorq_s32(d, m), m);
        vst1q_s32(out + 4*k, vaddq_s32(vld1q_s32(in + 4*k), d));
    }

#elifdef ARCH_X86_AVX2

    __m256i s[7];
    #pragma clang loop unroll(full)
    for (int k = 0; k < 7; ++k) s[k] = _mm256_setzero_si256();

    for (unsigned long long f = move.flipped; f; f &= f - 1) {
        const int* const e = PATT_W[std::countr_zero(f)];
        #pragma clang loop unroll(full)
        for (int k = 0; k < 7; ++k)
            s[k] = _mm256_add_epi32(s[k], _mm256_load_si256((const __m256i*)(e + 8*k)));
    }

    const __m256i m = _mm256_set1_epi32(sign);
    #pragma clang loop unroll(full)
    for (int k = 0; k < 7; ++k) {
        __m256i d = _mm256_add_epi32(_mm256_load_si256((const __m256i*)(w + 8*k)), _mm256_slli_epi32(s[k], 1));
        d = _mm256_sub_epi32(_mm256_xor_si256(d, m), m);
        _mm256_storeu_si256((__m256i*)(out + 8*k),
            _mm256_add_epi32(_mm256_loadu_si256((const __m256i*)(in + 8*k)), d));
    }

#endif
}

void RXBBPatterns::patterns_check(const RXMove& move) const {

    unsigned long long discs[2];
    discs[board.player]     = board.discs[board.player] | move.flipped | move.square;
    discs[board.player ^ 1] = board.discs[board.player ^ 1] ^ move.flipped;

    RXBBPatterns ref;
    ref.pattern->clear();
    for (int sq = 0; sq < 64; ++sq) {
        const unsigned long long bit = 1ULL << sq;
        if      (discs[BLACK] & bit) ref.set_disc(sq, BLACK);
        else if (discs[WHITE] & bit) ref.set_disc(sq, WHITE);
    }

    for (unsigned int i = 0; i < RXPattern::N_PATTERNS; ++i)
        if (ref.pattern->patt[i] != move.pattern->patt[i]) {
            std::fprintf(stderr, "PATTERN %u : case %d joueur %d\n", i, int(move.position), int(board.player));
            std::abort();
        }
}

