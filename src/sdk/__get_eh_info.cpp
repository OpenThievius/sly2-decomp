/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
extern "C" {
extern void *(*g_pfnGetEhContext)();
void *__get_eh_info(void) {
    return (char *)g_pfnGetEhContext() + 8;
}
}
