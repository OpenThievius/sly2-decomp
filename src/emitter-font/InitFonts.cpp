#include "types.h"
#include "zpr.h"
#include "fontf.h"
#include "cfont.h"
extern "C" void InitZpr__FP3ZPR3ZPKP2LO(ZPR *, int, int);
extern "C" void LoadBuiltInFont(CFONT *font, const FONTD *descriptor, ZPR *videoMemory);
extern "C" CFONT B_002DE770[];
extern "C" const FONTD *D_002BE320[];
extern "C" void InitFonts(void)
{
    ZPR zpr;
    InitZpr__FP3ZPR3ZPKP2LO(&zpr, 0x1000, 0x1800);
    for (int index = 0; index < 2; index++) {
        const FONTD *pfontd = D_002BE320[index];
        LoadBuiltInFont(&B_002DE770[index], pfontd, &zpr);
    }
}
