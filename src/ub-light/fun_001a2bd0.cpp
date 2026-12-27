// SPDX-License-Identifier: GPL-3.0-or-later
extern "C" {
void func_001A2C48(int *, int **);
extern int B_002E1E54;
}

extern "C" void func_001A2BD0(int ilanguage)
{
    if (ilanguage == -1) {
        int clanguage;
        int *ailanguage;
        func_001A2C48(&clanguage, &ailanguage);
        B_002E1E54 = *ailanguage;
    } else {
        B_002E1E54 = ilanguage;
    }
}
