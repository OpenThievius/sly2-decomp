#include "m2c_macros.h"

extern s32 g_cshd;
extern void *g_ashd;
extern s32 g_cbmp;
extern void *g_abmp;
extern s32 g_cpalette;
extern void *g_apalette;
extern s32 B_003DD000;
extern void *B_003DD004;

void ClearShaderTables(void) {
    g_cshd = 0;
    g_ashd = 0;
    g_cbmp = 0;
    g_abmp = 0;
    g_cpalette = 0;
    g_apalette = 0;
    B_003DD000 = 0;
    B_003DD004 = 0;
}
