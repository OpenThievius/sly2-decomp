/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "libcstate.h"
extern "C" {
s64 _strtol_r(int *, const char *, char **, int);
extern LIBCSTATE *g_preent;
s64 func_00234580(const char *text, char **end, int base) {
    return _strtol_r(&g_preent->errorNumber, text, end, base);
}
}
