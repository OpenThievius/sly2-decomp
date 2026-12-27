#include "types.h"
#include "vu0inline.h"
#include "sly2.h"
#include "fbsprite.h"
#include "screen.h"
struct CM;
extern "C" const AFFINE2D RO_002A3A10;
extern CM B_002DDF40;
struct LO;
extern "C" QW PosLoWorld(LO *plo);
extern "C" QW ConvertCmWorldToScreen(CM *, QW);
extern "C" void UpdateSpriteInstance(SPRITE *, float, int, AFFINE2D *, RGBA *, RGBA *);
#include "ps2inline.h"

extern "C" void UpdateRootSprite(float dt, SPRITE *sprite)
{
    if (sprite->fRoot == 0) return;
    AFFINE2D xf = RO_002A3A10;
    if (sprite->pmovie->plo != 0) {
        QW pos = PosLoWorld((LO *)sprite->pmovie->plo);
        QW screen = ConvertCmWorldToScreen(&B_002DDF40, pos);
        float x = LaneX(screen) * SCREEN_CENTER_X;
        float y = LaneYInGeneralRegister(screen) * -SCREEN_CENTER_Y;
        xf.e = x + SCREEN_CENTER_X;
        xf.f = y + SCREEN_CENTER_Y;
    }
    if (sprite->pmovie->pxf != 0) {
        xf = Mult(xf, *sprite->pmovie->pxf);
    }
    RGBA add[4];
    RGBA mul[4];
    *(u32 *)&add[0] = NEUTRAL_ADD;
    *(u32 *)&mul[0] = NEUTRAL_MUL;
    UpdateSpriteInstance(sprite, dt, 0, &xf, add, mul);
}
