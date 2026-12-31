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

#ifndef RXPATTERN_HPP
#define RXPATTERN_HPP




class alignas(64) RXPattern {
    

public:

    static constexpr unsigned int N_PATTERNS     = 50;  // logique métier
    static constexpr unsigned int N_PATTERNS_PAD = 64;  // allocation réelle 64*4 = 256 bytes

    int patt[N_PATTERNS_PAD];

        
    //set White disc
    void set_disc_A1(const int s);  void set_disc_B1(const int s);  void set_disc_C1(const int s);  void set_disc_D1(const int s);  void set_disc_E1(const int s);  void set_disc_F1(const int s);  void set_disc_G1(const int s);  void set_disc_H1(const int s);
    void set_disc_A2(const int s);  void set_disc_B2(const int s);  void set_disc_C2(const int s);  void set_disc_D2(const int s);  void set_disc_E2(const int s);  void set_disc_F2(const int s);  void set_disc_G2(const int s);  void set_disc_H2(const int s);
    void set_disc_A3(const int s);  void set_disc_B3(const int s);  void set_disc_C3(const int s);  void set_disc_D3(const int s);  void set_disc_E3(const int s);  void set_disc_F3(const int s);  void set_disc_G3(const int s);  void set_disc_H3(const int s);
    void set_disc_A4(const int s);  void set_disc_B4(const int s);  void set_disc_C4(const int s);  void set_disc_D4(const int s);  void set_disc_E4(const int s);  void set_disc_F4(const int s);  void set_disc_G4(const int s);  void set_disc_H4(const int s);
    void set_disc_A5(const int s);  void set_disc_B5(const int s);  void set_disc_C5(const int s);  void set_disc_D5(const int s);  void set_disc_E5(const int s);  void set_disc_F5(const int s);  void set_disc_G5(const int s);  void set_disc_H5(const int s);
    void set_disc_A6(const int s);  void set_disc_B6(const int s);  void set_disc_C6(const int s);  void set_disc_D6(const int s);  void set_disc_E6(const int s);  void set_disc_F6(const int s);  void set_disc_G6(const int s);  void set_disc_H6(const int s);
    void set_disc_A7(const int s);  void set_disc_B7(const int s);  void set_disc_C7(const int s);  void set_disc_D7(const int s);  void set_disc_E7(const int s);  void set_disc_F7(const int s);  void set_disc_G7(const int s);  void set_disc_H7(const int s);
    void set_disc_A8(const int s);  void set_disc_B8(const int s);  void set_disc_C8(const int s);  void set_disc_D8(const int s);  void set_disc_E8(const int s);  void set_disc_F8(const int s);  void set_disc_G8(const int s);  void set_disc_H8(const int s);
    
    
    void clear();
    
    /* DEBUG */
    friend std::ostream& operator<<(std::ostream& os, RXPattern& pattern);

    
};

inline void RXPattern::clear() {
    
    for(unsigned int i = 0; i< N_PATTERNS; ++i)
        patt[i] = 0;
    
}


inline void RXPattern::set_disc_A1(const int s) { patt[12]  += s *      1; patt[14]  += s *      3; patt[17]  += s *   6561; patt[22]  += s *      9; patt[25]  += s *   2187; patt[26]  += s *    243; patt[33]  += s *    243; patt[46]  += s *     81; };
inline void RXPattern::set_disc_B1(const int s) { patt[ 9]  += s *      1; patt[14]  += s *      9; patt[18]  += s *      9; patt[22]  += s *     27; patt[25]  += s *   6561; patt[26]  += s *    729; patt[33]  += s *     81; patt[37]  += s *   2187; patt[46]  += s *   2187; };
inline void RXPattern::set_disc_C1(const int s) { patt[ 5]  += s *      1; patt[14]  += s *     27; patt[18]  += s *     27; patt[22]  += s *     81; patt[26]  += s *   2187; patt[41]  += s *   2187; patt[46]  += s *   6561; };
inline void RXPattern::set_disc_D1(const int s) { patt[ 1]  += s *      1; patt[14]  += s *     81; patt[18]  += s *     81; patt[26]  += s *   6561; patt[30]  += s *  19683; patt[45]  += s *   2187; patt[46]  += s *  59049; };
inline void RXPattern::set_disc_E1(const int s) { patt[ 0]  += s *     81; patt[14]  += s *    243; patt[18]  += s *    243; patt[26]  += s *  19683; patt[30]  += s *   6561; patt[43]  += s *      1; patt[47]  += s *      1; };
inline void RXPattern::set_disc_F1(const int s) { patt[ 4]  += s *    243; patt[14]  += s *    729; patt[18]  += s *    729; patt[22]  += s *    243; patt[30]  += s *   2187; patt[39]  += s *      1; patt[47]  += s *      9; };
inline void RXPattern::set_disc_G1(const int s) { patt[ 8]  += s *    729; patt[14]  += s *   2187; patt[18]  += s *   2187; patt[22]  += s *    729; patt[23]  += s *      3; patt[27]  += s *     81; patt[30]  += s *    729; patt[35]  += s *      1; patt[47]  += s *     27; };
inline void RXPattern::set_disc_H1(const int s) { patt[13]  += s *   2187; patt[14]  += s *   6561; patt[15]  += s *      3; patt[22]  += s *   2187; patt[23]  += s *      9; patt[27]  += s *    243; patt[30]  += s *    243; patt[47]  += s *     81; };

inline void RXPattern::set_disc_A2(const int s) { patt[11]  += s *    729; patt[17]  += s *   2187; patt[21]  += s *   2187; patt[22]  += s *      3; patt[25]  += s *    729; patt[26]  += s *     81; patt[33]  += s *    729; patt[34]  += s *      1; patt[46]  += s *     27; };
inline void RXPattern::set_disc_B2(const int s) { patt[12]  += s *      3; patt[14]  += s *      1; patt[17]  += s *  19683; patt[22]  += s *      1; patt[25]  += s *  19683; patt[26]  += s *     27; patt[33]  += s *     27; patt[34]  += s *      3; patt[37]  += s *    729; patt[46]  += s *    243; };
inline void RXPattern::set_disc_C2(const int s) { patt[ 9]  += s *      3; patt[18]  += s *      3; patt[26]  += s *      9; patt[34]  += s *      9; patt[41]  += s *    729; patt[46]  += s *  19683; };
inline void RXPattern::set_disc_D2(const int s) { patt[ 0]  += s *     27; patt[ 5]  += s *      3; patt[18]  += s *      1; patt[26]  += s *      3; patt[30]  += s *      1; patt[34]  += s *     27; patt[45]  += s *    729; };
inline void RXPattern::set_disc_E2(const int s) { patt[ 1]  += s *      3; patt[ 4]  += s *     81; patt[18]  += s *  19683; patt[26]  += s *      1; patt[30]  += s *      3; patt[34]  += s *     81; patt[43]  += s *      3; };
inline void RXPattern::set_disc_F2(const int s) { patt[ 8]  += s *    243; patt[18]  += s *   6561; patt[30]  += s *      9; patt[34]  += s *    243; patt[39]  += s *      3; patt[47]  += s *      3; };
inline void RXPattern::set_disc_G2(const int s) { patt[13]  += s *    729; patt[14]  += s *  19683; patt[15]  += s *      1; patt[22]  += s *  19683; patt[23]  += s *      1; patt[27]  += s *     27; patt[30]  += s *     27; patt[34]  += s *    729; patt[35]  += s *      3; patt[47]  += s *    243; };
inline void RXPattern::set_disc_H2(const int s) { patt[10]  += s *      1; patt[15]  += s *      9; patt[19]  += s *      9; patt[22]  += s *   6561; patt[23]  += s *     27; patt[27]  += s *    729; patt[30]  += s *     81; patt[34]  += s *   2187; patt[47]  += s *   2187; };

inline void RXPattern::set_disc_A3(const int s) { patt[ 7]  += s *    243; patt[17]  += s *    729; patt[21]  += s *    729; patt[25]  += s *    243; patt[33]  += s *   2187; patt[38]  += s *      1; patt[46]  += s *      9; };
inline void RXPattern::set_disc_B3(const int s) { patt[11]  += s *    243; patt[21]  += s *   6561; patt[33]  += s *      9; patt[37]  += s *    243; patt[38]  += s *      3; patt[46]  += s *      3; };
inline void RXPattern::set_disc_C3(const int s) { patt[ 0]  += s *      9; patt[12]  += s *      9; patt[38]  += s *      9; patt[41]  += s *    243; patt[46]  += s *    729; };
inline void RXPattern::set_disc_D3(const int s) { patt[ 4]  += s *     27; patt[ 9]  += s *      9; patt[38]  += s *     27; patt[45]  += s *    243; };
inline void RXPattern::set_disc_E3(const int s) { patt[ 5]  += s *      9; patt[ 8]  += s *     81; patt[38]  += s *     81; patt[43]  += s *      9; };
inline void RXPattern::set_disc_F3(const int s) { patt[ 1]  += s *      9; patt[13]  += s *    243; patt[38]  += s *    243; patt[39]  += s *      9; patt[47]  += s *    729; };
inline void RXPattern::set_disc_G3(const int s) { patt[10]  += s *      3; patt[19]  += s *      3; patt[27]  += s *      9; patt[35]  += s *      9; patt[38]  += s *    729; patt[47]  += s *  19683; };
inline void RXPattern::set_disc_H3(const int s) { patt[ 6]  += s *      1; patt[15]  += s *     27; patt[19]  += s *     27; patt[23]  += s *     81; patt[27]  += s *   2187; patt[38]  += s *   2187; patt[47]  += s *   6561; };

inline void RXPattern::set_disc_A4(const int s) { patt[ 3]  += s *     81; patt[17]  += s *    243; patt[21]  += s *    243; patt[29]  += s *  19683; patt[33]  += s *   6561; patt[42]  += s *      1; patt[46]  += s *      1; };
inline void RXPattern::set_disc_B4(const int s) { patt[ 0]  += s *      3; patt[ 7]  += s *     81; patt[21]  += s *  19683; patt[29]  += s *      1; patt[33]  += s *      3; patt[37]  += s *     81; patt[42]  += s *      3; };
inline void RXPattern::set_disc_C4(const int s) { patt[ 4]  += s *      9; patt[11]  += s *     81; patt[41]  += s *     81; patt[42]  += s *      9; };
inline void RXPattern::set_disc_D4(const int s) { patt[ 8]  += s *     27; patt[12]  += s *     27; patt[42]  += s *     27; patt[45]  += s *     81; };
inline void RXPattern::set_disc_E4(const int s) { patt[ 9]  += s *     27; patt[13]  += s *     81; patt[42]  += s *     81; patt[43]  += s *     27; };
inline void RXPattern::set_disc_F4(const int s) { patt[ 5]  += s *     27; patt[10]  += s *      9; patt[39]  += s *     27; patt[42]  += s *    243; };
inline void RXPattern::set_disc_G4(const int s) { patt[ 1]  += s *     27; patt[ 6]  += s *      3; patt[19]  += s *      1; patt[27]  += s *      3; patt[31]  += s *      1; patt[35]  += s *     27; patt[42]  += s *    729; };
inline void RXPattern::set_disc_H4(const int s) { patt[ 2]  += s *      1; patt[15]  += s *     81; patt[19]  += s *     81; patt[27]  += s *   6561; patt[31]  += s *  19683; patt[42]  += s *   2187; patt[47]  += s *  59049; };

inline void RXPattern::set_disc_A5(const int s) { patt[ 0]  += s *      1; patt[17]  += s *     81; patt[21]  += s *     81; patt[29]  += s *   6561; patt[33]  += s *  19683; patt[44]  += s *   2187; patt[49]  += s *  59049; };
inline void RXPattern::set_disc_B5(const int s) { patt[ 3]  += s *     27; patt[ 4]  += s *      3; patt[21]  += s *      1; patt[29]  += s *      3; patt[33]  += s *      1; patt[37]  += s *     27; patt[44]  += s *    729; };
inline void RXPattern::set_disc_C5(const int s) { patt[ 7]  += s *     27; patt[ 8]  += s *      9; patt[41]  += s *     27; patt[44]  += s *    243; };
inline void RXPattern::set_disc_D5(const int s) { patt[11]  += s *     27; patt[13]  += s *     27; patt[44]  += s *     81; patt[45]  += s *     27; };
inline void RXPattern::set_disc_E5(const int s) { patt[10]  += s *     27; patt[12]  += s *     81; patt[43]  += s *     81; patt[44]  += s *     27; };
inline void RXPattern::set_disc_F5(const int s) { patt[ 6]  += s *      9; patt[ 9]  += s *     81; patt[39]  += s *     81; patt[44]  += s *      9; };
inline void RXPattern::set_disc_G5(const int s) { patt[ 2]  += s *      3; patt[ 5]  += s *     81; patt[19]  += s *  19683; patt[27]  += s *      1; patt[31]  += s *      3; patt[35]  += s *     81; patt[44]  += s *      3; };
inline void RXPattern::set_disc_H5(const int s) { patt[ 1]  += s *     81; patt[15]  += s *    243; patt[19]  += s *    243; patt[27]  += s *  19683; patt[31]  += s *   6561; patt[44]  += s *      1; patt[48]  += s *      1; };

inline void RXPattern::set_disc_A6(const int s) { patt[ 4]  += s *      1; patt[17]  += s *     27; patt[21]  += s *     27; patt[25]  += s *     81; patt[29]  += s *   2187; patt[40]  += s *   2187; patt[49]  += s *   6561; };
inline void RXPattern::set_disc_B6(const int s) { patt[ 8]  += s *      3; patt[21]  += s *      3; patt[29]  += s *      9; patt[37]  += s *      9; patt[40]  += s *    729; patt[49]  += s *  19683; };
inline void RXPattern::set_disc_C6(const int s) { patt[ 3]  += s *      9; patt[13]  += s *      9; patt[40]  += s *    243; patt[41]  += s *      9; patt[49]  += s *    729; };
inline void RXPattern::set_disc_D6(const int s) { patt[ 7]  += s *      9; patt[10]  += s *     81; patt[40]  += s *     81; patt[45]  += s *      9; };
inline void RXPattern::set_disc_E6(const int s) { patt[ 6]  += s *     27; patt[11]  += s *      9; patt[40]  += s *     27; patt[43]  += s *    243; };
inline void RXPattern::set_disc_F6(const int s) { patt[ 2]  += s *      9; patt[12]  += s *    243; patt[39]  += s *    243; patt[40]  += s *      9; patt[48]  += s *    729; };
inline void RXPattern::set_disc_G6(const int s) { patt[ 9]  += s *    243; patt[19]  += s *   6561; patt[31]  += s *      9; patt[35]  += s *    243; patt[40]  += s *      3; patt[48]  += s *      3; };
inline void RXPattern::set_disc_H6(const int s) { patt[ 5]  += s *    243; patt[15]  += s *    729; patt[19]  += s *    729; patt[23]  += s *    243; patt[31]  += s *   2187; patt[40]  += s *      1; patt[48]  += s *      9; };

inline void RXPattern::set_disc_A7(const int s) { patt[ 8]  += s *      1; patt[17]  += s *      9; patt[21]  += s *      9; patt[24]  += s *   6561; patt[25]  += s *     27; patt[29]  += s *    729; patt[32]  += s *     81; patt[36]  += s *   2187; patt[49]  += s *   2187; };
inline void RXPattern::set_disc_B7(const int s) { patt[13]  += s *      3; patt[16]  += s *  19683; patt[17]  += s *      1; patt[24]  += s *  19683; patt[25]  += s *      1; patt[29]  += s *     27; patt[32]  += s *     27; patt[36]  += s *    729; patt[37]  += s *      3; patt[49]  += s *    243; };
inline void RXPattern::set_disc_C7(const int s) { patt[10]  += s *    243; patt[20]  += s *   6561; patt[32]  += s *      9; patt[36]  += s *    243; patt[41]  += s *      3; patt[49]  += s *      3; };
inline void RXPattern::set_disc_D7(const int s) { patt[ 3]  += s *      3; patt[ 6]  += s *     81; patt[20]  += s *  19683; patt[28]  += s *      1; patt[32]  += s *      3; patt[36]  += s *     81; patt[45]  += s *      3; };
inline void RXPattern::set_disc_E7(const int s) { patt[ 2]  += s *     27; patt[ 7]  += s *      3; patt[20]  += s *      1; patt[28]  += s *      3; patt[32]  += s *      1; patt[36]  += s *     27; patt[43]  += s *    729; };
inline void RXPattern::set_disc_F7(const int s) { patt[11]  += s *      3; patt[20]  += s *      3; patt[28]  += s *      9; patt[36]  += s *      9; patt[39]  += s *    729; patt[48]  += s *  19683; };
inline void RXPattern::set_disc_G7(const int s) { patt[12]  += s *    729; patt[15]  += s *  19683; patt[16]  += s *      1; patt[23]  += s *  19683; patt[24]  += s *      1; patt[28]  += s *     27; patt[31]  += s *     27; patt[35]  += s *    729; patt[36]  += s *      3; patt[48]  += s *    243; };
inline void RXPattern::set_disc_H7(const int s) { patt[ 9]  += s *    729; patt[15]  += s *   2187; patt[19]  += s *   2187; patt[23]  += s *    729; patt[24]  += s *      3; patt[28]  += s *     81; patt[31]  += s *    729; patt[36]  += s *      1; patt[48]  += s *     27; };

inline void RXPattern::set_disc_A8(const int s) { patt[13]  += s *      1; patt[16]  += s *   6561; patt[17]  += s *      3; patt[24]  += s *   2187; patt[25]  += s *      9; patt[29]  += s *    243; patt[32]  += s *    243; patt[49]  += s *     81; };
inline void RXPattern::set_disc_B8(const int s) { patt[10]  += s *    729; patt[16]  += s *   2187; patt[20]  += s *   2187; patt[24]  += s *    729; patt[25]  += s *      3; patt[29]  += s *     81; patt[32]  += s *    729; patt[37]  += s *      1; patt[49]  += s *     27; };
inline void RXPattern::set_disc_C8(const int s) { patt[ 6]  += s *    243; patt[16]  += s *    729; patt[20]  += s *    729; patt[24]  += s *    243; patt[32]  += s *   2187; patt[41]  += s *      1; patt[49]  += s *      9; };
inline void RXPattern::set_disc_D8(const int s) { patt[ 2]  += s *     81; patt[16]  += s *    243; patt[20]  += s *    243; patt[28]  += s *  19683; patt[32]  += s *   6561; patt[45]  += s *      1; patt[49]  += s *      1; };
inline void RXPattern::set_disc_E8(const int s) { patt[ 3]  += s *      1; patt[16]  += s *     81; patt[20]  += s *     81; patt[28]  += s *   6561; patt[32]  += s *  19683; patt[43]  += s *   2187; patt[48]  += s *  59049; };
inline void RXPattern::set_disc_F8(const int s) { patt[ 7]  += s *      1; patt[16]  += s *     27; patt[20]  += s *     27; patt[24]  += s *     81; patt[28]  += s *   2187; patt[39]  += s *   2187; patt[48]  += s *   6561; };
inline void RXPattern::set_disc_G8(const int s) { patt[11]  += s *      1; patt[16]  += s *      9; patt[20]  += s *      9; patt[23]  += s *   6561; patt[24]  += s *     27; patt[28]  += s *    729; patt[31]  += s *     81; patt[35]  += s *   2187; patt[48]  += s *   2187; };
inline void RXPattern::set_disc_H8(const int s) { patt[12]  += s *   2187; patt[15]  += s *   6561; patt[16]  += s *      3; patt[23]  += s *   2187; patt[24]  += s *      9; patt[28]  += s *    243; patt[31]  += s *    243; patt[48]  += s *     81; };




#endif
