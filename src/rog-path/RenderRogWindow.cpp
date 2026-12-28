#include "sly2.h"
#include "vu0inline.h"
#include "vectorquad.h"
#include "rogwindow.h"
#include "rtalo.h"
#include "vifs.h"
struct FLOAT3_1BE6F0 { float x, y, z; };
struct VECTOR4_1BE6F0 { FLOAT3_1BE6F0 xyz; float w; };
extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
MATRIX4 *PmatLoWorld(LO *plo);
QW *__as__6VECTORG9VU_VECTOR(QW *self, QW value);
float tanf(float);
void BuildSimpleProjectionMatrix__FffffffP7MATRIX4(MATRIX4 *, float, float, float, float, float, float);
void CombineEyeLookAtProj(const MATRIX4 *eye, const MATRIX4 *proj, MATRIX4 *out);
sptr WriteVifFlush(VIFS *vifs);
sptr WriteVifFlushA(VIFS *vifs);
void AddVifDirect__4VIFSiP2QWi(VIFS *, int, QW *, int);
extern char D_002C1F00[];
extern char D_002C1F10[];
/* uploads the window's render target packet and its camera's matrices */
void RenderRogWindow(ROGWINDOW *pwindow, VIFS *pvifs)
{
    if (pwindow->pcamobj) {
        RTALO *prtaloView = pwindow->pcamobj;
        LO *plo = prtaloView->ploCamera ? prtaloView->ploCamera : prtaloView;
        MATRIX4 *pmat = PmatLoWorld(plo);
        QW world[3];
        QW look[3];
        MATRIX4 matCam;
        VECTORQUAD vecMinusOne; /* stored and not read */
        MATRIX4 *mat = &matCam;
        QW minusOne = VectorFromFloat(-1.0f);
        QW row0 = pmat->row[0];
        world[0] = row0;
        QW row1 = pmat->row[1];
        world[1] = row1;
        QW row2 = pmat->row[2];
        QW negZ = VectorScaleX(row2, minusOne);
        QW negX = VectorScaleX(row0, minusOne);
        vecMinusOne.q = minusOne;
        look[0] = negZ;
        look[1] = negX;
        look[2] = world[1];
        world[2] = row2;
        QW pos = PosLoWorld(plo);
        __as__6VECTORG9VU_VECTOR(&mat->row[3], pos);
        mat->row[0] = look[0];
        float aspect = (float)pwindow->width / (float)pwindow->height;
        mat->row[1] = look[1];
        mat->row[2] = look[2];
        ((int *)&matCam.row[2])[3] = 0;
        ((int *)&matCam.row[1])[3] = 0;
        ((int *)&matCam.row[0])[3] = 0;
        ((float *)&mat->row[3])[3] = 1.0f;
        RTALO *pcamera = pwindow->pcamobj;
        float tangent = tanf(pcamera->radFov * 0.5f);
        MATRIX4 projection;
        MATRIX4 combined;
        VECTOR4_1BE6F0 params[2];
        BuildSimpleProjectionMatrix__FffffffP7MATRIX4(&projection, (float)pwindow->width / (tangent * aspect * 4096.0f), (float)pwindow->height / (tangent * 4096.0f), 0.0f, 0.0f, pwindow->pcamobj->sNear, pwindow->pcamobj->sFar);
        CombineEyeLookAtProj(mat, &projection, &combined);
        RTALO *prtalo = pwindow->pcamobj;
        float sNear = prtalo->sNear;
        float sFar = prtalo->sFar;
        params[0].xyz = *(FLOAT3_1BE6F0 *)D_002C1F00;
        float ratio = (sNear + sFar) / (sNear - sFar);
        float scale = prtalo->sNear * (1.0f - ratio);
        params[0].w = 1.0f / scale;
        params[1].xyz = *(FLOAT3_1BE6F0 *)D_002C1F10;
        params[1].w = -ratio / (prtalo->sNear * (1.0f - ratio));
        pvifs->AddDmaCnt();
        WriteVifFlush(pvifs);
        AddVifDirect__4VIFSiP2QWi(pvifs, pwindow->cqwTarget, pwindow->aqwTarget, 0);
        WriteVifFlushA(pvifs);
        pvifs->AddVifBaseOffset(0, 0);
        pvifs->AddVifUnpack(UPK_V4_32, 4, &combined, 2);
        pvifs->AddVifUnpack(UPK_V4_32, 4, mat, 6);
        pvifs->AddVifUnpack(UPK_V4_32, 2, params, 0);
        pvifs->AddVifBaseOffset(0x32, 0x1E7);
        pvifs->EndDmaCnt();
    }
}
}
