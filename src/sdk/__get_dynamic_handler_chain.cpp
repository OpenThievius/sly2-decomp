/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
extern "C" {
extern void *(*g_pfnGetEhContext)();
void *__get_dynamic_handler_chain(void) {
    return (char *)g_pfnGetEhContext() + 4;
}
}
