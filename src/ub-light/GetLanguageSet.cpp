// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
extern "C" {
struct LANGUAGESET { s32 clanguage; s32 *ailanguage; };

/* the entries of D_002BFBD0: PAL has one more */
#ifdef VERSION_EU
#define C_PAIR 8U
#else
#define C_PAIR 7U
#endif

extern u32 g_ilanguageset;
extern LANGUAGESET D_002BFBD0[];

void GetLanguageSet(s32 *pclanguage, s32 **pailanguage) {
    if (g_ilanguageset >= C_PAIR) {
        g_ilanguageset = 0;
    }
    LANGUAGESET *pset = &D_002BFBD0[g_ilanguageset];
    if (pclanguage != 0) {
        *pclanguage = pset->clanguage;
    }
    if (pailanguage != 0) {
        *pailanguage = pset->ailanguage;
    }
}

}
