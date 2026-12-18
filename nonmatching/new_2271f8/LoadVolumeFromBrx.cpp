#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "xfm.h"

struct CBinaryInputStream;
struct VOLUMEGEOM {
    s32 cvert;
    void *averts;
};
struct VOLUME : XFM {
    u8 bspc[0x10];
    VOLUMEGEOM geom;
    u8 unknown_0xF8[0x18];
    QW center;
    u32 radiusSquared;
};

extern "C" void LoadXfmFromBrx(void *, CBinaryInputStream *);
extern "C" void CBinaryInputStream_ReadGeom(CBinaryInputStream *, VOLUMEGEOM *);
extern "C" void CBinaryInputStream_ReadBspc(CBinaryInputStream *, VOLUMEGEOM *, void *);
extern "C" QW VecMinOfVerts(s32, void *);
extern "C" QW VecMaxOfVerts(s32, void *);

extern "C" void LoadVolumeFromBrx(VOLUME *pvolume, CBinaryInputStream *pbis)
{
    LoadXfmFromBrx(pvolume, pbis);
    CBinaryInputStream_ReadGeom(pbis, &pvolume->geom);
    CBinaryInputStream_ReadBspc(pbis, &pvolume->geom, pvolume->bspc);
    if (pvolume->geom.cvert > 0) {
        QW minimum = VecMinOfVerts(pvolume->geom.cvert, pvolume->geom.averts);
        QW maximum = VecMaxOfVerts(pvolume->geom.cvert, pvolume->geom.averts);
        VectorHolder half = VectorHolderFromFloat(0.5f);
        QW center = BlendX(half.m_q, minimum, half.m_q, maximum);
        pvolume->center = center;
        pvolume->radiusSquared = VectorWordX(SquaredLength(VectorSub(center, minimum)));
    } else {
        *(f32 *)&pvolume->radiusSquared = -3.4028235e38f;
    }
}
