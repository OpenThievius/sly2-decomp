/* SPDX-License-Identifier: GPL-3.0-or-later */
/* LOCALESTRINGS, the .rodata object at 0x2A68A0: the names of the languages (english .. chinese, "lang:#nil", "lang:#unknown") and of the
   regions (america, europe1, europe5, europe11, japan, korea, china, "region:#nil", "region:#unknown"), one string each, padded to a
   multiple of 4. The table at 0x2BFBD0 (ub-light) points at the strings; the empty strings are padding that retail's layout keeps as
   its own strings. C and C++. */
#ifndef SLY2_LOCALESTRINGS_H
#define SLY2_LOCALESTRINGS_H

struct LOCALESTRINGS {
    /* 0x0 */ char chzEnglish[8];
    /* 0x8 */ char chzFrench[8];
    /* 0x10 */ char chzItalian[8];
    /* 0x18 */ char chzGerman[8];
    /* 0x20 */ char chzSpanish[8];
    /* 0x28 */ char chzDutch[8];
    /* 0x30 */ char chzPortuguese[12];
    /* 0x3C */ char chzEmpty_0x3C[4];
    /* 0x40 */ char chzDanish[8];
    /* 0x48 */ char chzFinnish[8];
    /* 0x50 */ char chzNorwegian[12];
    /* 0x5C */ char chzEmpty_0x5C[4];
    /* 0x60 */ char chzSwedish[8];
    /* 0x68 */ char chzJapanese[12];
    /* 0x74 */ char chzEmpty_0x74[4];
    /* 0x78 */ char chzKorean[8];
    /* 0x80 */ char chzChinese[8];
    /* 0x88 */ char chzLangNil[12];
    /* 0x94 */ char chzEmpty_0x94[4];
    /* 0x98 */ char chzLangUnknown[16];
    /* 0xA8 */ char chzAmerica[8];
    /* 0xB0 */ char chzEurope1[8];
    /* 0xB8 */ char chzEurope5[8];
    /* 0xC0 */ char chzEurope11[12];
    /* 0xCC */ char chzEmpty_0xCC[4];
    /* 0xD0 */ char chzJapan[8];
    /* 0xD8 */ char chzKorea[8];
    /* 0xE0 */ char chzChina[8];
    /* 0xE8 */ char chzRegionNil[12];
    /* 0xF4 */ char chzEmpty_0xEC[4];
    /* 0xF8 */ char chzRegionUnknown[16];
    /* 0x108 */ char chzEmpty_0x100[4];
    /* 0x10C */ char chzEmpty_0x104[4];
};

#if defined(__mips__)
typedef char check_LOCALESTRINGS_size[(sizeof(struct LOCALESTRINGS) == 0x110) ? 1 : -1];
#endif
#endif
