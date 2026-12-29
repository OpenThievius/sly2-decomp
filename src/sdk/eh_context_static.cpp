/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "ehcontext.h"
extern "C" {
void *memset(void *, int, unsigned);
extern EHCONTEXT g_ehcontextStatic;
extern s32 g_fEhContextStaticInitialized; /* set once the context is built */
extern u8 g_apvEhDynamicHandlers;  /* where the context's handler chain starts */
EHCONTEXT *eh_context_static(void) {
    if (g_fEhContextStaticInitialized == 0) {
        g_fEhContextStaticInitialized = 1;
        memset(&g_ehcontextStatic, 0, 0x10);
        g_ehcontextStatic.dynamicHandlerChain = &g_apvEhDynamicHandlers;
    }
    return &g_ehcontextStatic;
}
}
