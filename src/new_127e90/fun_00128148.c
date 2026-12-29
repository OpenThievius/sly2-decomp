#include "m2c_macros.h"

extern void *g_ppairFirst;
extern void *g_ppairMark;
extern void *g_pvarbFirst;
extern void *g_pvarbMark;
extern void *g_pframeFirst;
extern void *g_pframeMark;
extern void *g_pprocFirst;
extern void *g_pprocMark;
extern void *g_psidebagFirst;
extern void *g_psidebagMark;
extern void *g_pmethodFirst;
extern void *g_pmethodMark;

void func_00128148(void *pv) {
    g_ppairMark = g_ppairFirst;
    g_pframeMark = g_pframeFirst;
    g_pvarbMark = g_pvarbFirst;
    g_pprocMark = g_pprocFirst;
    g_psidebagMark = g_psidebagFirst;
    g_pmethodMark = g_pmethodFirst;
}
