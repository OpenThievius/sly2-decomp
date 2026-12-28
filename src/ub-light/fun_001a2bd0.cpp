// SPDX-License-Identifier: GPL-3.0-or-later
extern "C" {
void GetLanguageSet(int *, int **);
extern int g_language;
}

extern "C" void func_001A2BD0(int ilanguage)
{
    if (ilanguage == -1) {
        int clanguage;
        int *ailanguage;
        GetLanguageSet(&clanguage, &ailanguage);
        g_language = *ailanguage;
    } else {
        g_language = ilanguage;
    }
}
