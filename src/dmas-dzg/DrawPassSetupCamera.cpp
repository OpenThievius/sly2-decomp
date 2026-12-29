#include "sly2.h"
#include "sw.h"
#include "cm.h"
#include "acr.h"
struct CLIPPARAM { VECTOR3 v; float w; };
#include "vifs.h"
extern "C" {
void AddDmaCallTag(DMAS *dmas, QW *chain);
sptr WriteVifFlush(VIFS *vifs);
void AddVifDirect__4VIFSiP2QWi(VIFS *vifs, s32 quadwordCount, QW *data, s32 interrupt);
void bevy_camera_cm_14f768(CM *pcm, int eye, const MATRIX4 *proj, MATRIX4 *out, MATRIX4 *view);
void BeginVu1ProgramA(void *, int, int);
extern char g_afrm[];
extern QW g_gifsClearDepth[];
extern QW g_aqwDrawEnvVif[];
extern QW B_002DF940[];
extern QW B_002DFA80[];
extern SW g_sw;
extern char D_002C1F00[];
extern char D_002C1F10[];
extern void *g_2dea4c;
void DrawPassSetupCamera(VIFS *pvifs, int forwardedFirst, int forwardedSecond) {
    CLIPPARAM params[2];
    QW mat[8];
    if (g_sw.field_0x3E38 != 0) {
        if (g_2dea4c == (void *)g_afrm) {
            AddDmaCallTag(pvifs, B_002DF940);
        } else {
            AddDmaCallTag(pvifs, B_002DFA80);
        }
    } else {
        AddDmaCallTag(pvifs, g_aqwDrawEnvVif);
    }
    pvifs->field_0x20 = 1;
    pvifs->AddDmaCnt();
    WriteVifFlush(pvifs);
    AddVifDirect__4VIFSiP2QWi(pvifs, 0x25, g_gifsClearDepth, 0);
    pvifs->AddVifBaseOffset(0, 0);
    params[0].v = *(VECTOR3 *)D_002C1F00;
    float ratio = (g_cm.sNearClip + g_cm.sFarClip) / (g_cm.sNearClip - g_cm.sFarClip);
    float scale = g_cm.sNearClip * (1.0f - ratio);
    params[0].w = 1.0f / scale;
    params[1].v = *(VECTOR3 *)D_002C1F10;
    params[1].w = -ratio / scale;
    pvifs->AddVifUnpack(UPK_V4_32, 2, params, 0);
    if (g_sw.field_0x3E38 != 0) {
        if (g_2dea4c == (void *)g_afrm) {
            bevy_camera_cm_14f768(&g_cm, 1, 0, (MATRIX4 *)mat, (MATRIX4 *)(mat + 4));
        } else {
            bevy_camera_cm_14f768(&g_cm, 2, 0, (MATRIX4 *)mat, (MATRIX4 *)(mat + 4));
        }
    } else {
        MATRIX4 *proj = &g_cm.matClip;
        MATRIX4 *view = &g_cm.mat;
        mat[0] = proj->row[0];
        mat[1] = proj->row[1];
        mat[2] = proj->row[2];
        mat[3] = proj->row[3];
        mat[4] = view->row[0];
        mat[5] = view->row[1];
        mat[6] = view->row[2];
        mat[7] = view->row[3];
    }
    pvifs->AddVifUnpack(UPK_V4_32, 4, mat, 2);
    pvifs->AddVifUnpack(UPK_V4_32, 4, mat + 4, 6);
    pvifs->AddVifUnpack(UPK_V4_32, 1, g_sw.vifParams, 0xA);
    pvifs->AddVifBaseOffset(0x32, 0x1E7);
    pvifs->EndDmaCnt();
    BeginVu1ProgramA(pvifs, forwardedFirst, forwardedSecond);
}
}
