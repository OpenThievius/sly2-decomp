#include "types.h"
#include "zpr.h"
#include "fontf.h"
#include "cfont.h"
extern "C" void InitZpr__FP3ZPR3ZPKP2LO(ZPR *, int, int);
extern "C" void LoadBuiltInFont(CFONT *font, const FONTD *descriptor, ZPR *videoMemory);
extern "C" CFONT g_afontBuiltIn[];
extern "C" const FONTD *g_apfontd[];
extern "C" void InitFonts(void)
{
    ZPR zpr;
    InitZpr__FP3ZPR3ZPKP2LO(&zpr, 0x1000, 0x1800);
    for (int index = 0; index < 2; index++) {
        const FONTD *pfontd = g_apfontd[index];
        LoadBuiltInFont(&g_afontBuiltIn[index], pfontd, &zpr);
    }
}
