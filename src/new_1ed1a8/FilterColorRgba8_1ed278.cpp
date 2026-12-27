#include "sw.h"
#include "sly2.h"
#include "rgba.h"
extern SW B_003DD490;
extern "C" {
void GreyColor_1ed2d8(VECTOR *);
void PackColorBytes(VECTOR *, int, RGBA *);
void UnpackColorBytes(RGBA *, VECTOR *);

/* Recolours a colour with GreyColor_1ed2d8 while the world's field_0x3E38 is set; alpha is kept. */
void FilterColorRgba8_1ed278(RGBA *prgba)
{
    VECTOR vec;
    if (B_003DD490.field_0x3E38 != 0) {
        RGBA copy = *prgba;
        UnpackColorBytes(&copy, &vec);
        GreyColor_1ed2d8(&vec);
        PackColorBytes(&vec, prgba->a, prgba);
    }
}
}
