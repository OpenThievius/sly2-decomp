#include "cfont.h"
struct CFont : CFONT {
    void PushScaling(float factorX, float factorY);
};

// Saves the scale and sets it to the font's first one times the factors. Retail saves the x scale as both.
void CFont::PushScaling(float factorX, float factorY)
{
    CFONTSCALE *saved = &ascale[scaleDepth++];
    saved->sx = scaleX;
    saved->sy = scaleX;
    scaleX = ascale[0].sx * factorX;
    scaleY = ascale[0].sy * factorY;
}
