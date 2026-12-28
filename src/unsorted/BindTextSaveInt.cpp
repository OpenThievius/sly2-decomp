// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "gamesave.h"
#include "savevars.h"
extern "C" const char RO_002A8AA0[];
extern "C" int sprintf(char *, const char *, ...);

extern "C" void BindTextSaveInt(char *out, SAVEPATH **pkey)
{
    SAVEPATH *key = *pkey;
    if (key && key->csym) {
        const char *format = RO_002A8AA0;
        int value = RefGetGameSaveValue(key, &g_savedata).m_tag.m_n;
        sprintf(out, format, value);
    }
}
