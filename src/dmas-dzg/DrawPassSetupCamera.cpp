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
void bevy_camera_cm_14f768(void *, int, int, void *, void *);
void func_0016E1A8(void *, int, int);
extern char B_002DEA50[];
extern QW B_002DF010[];
extern QW B_002DF800[];
extern QW B_002DF940[];
extern QW B_002DFA80[];
extern SW B_003DD490;
extern char D_002C1F00[];
extern char D_002C1F10[];
extern void *g_2dea4c;
void DrawPassSetupCamera(VIFS *pvifs, int forwardedFirst, int forwardedSecond) {
    CLIPPARAM params[2];
    QW mat[8];
    if (B_003DD490.field_0x3E38 != 0) {
        if (g_2dea4c == (void *)B_002DEA50) {
            AddDmaCallTag(pvifs, B_002DF940);
        } else {
            AddDmaCallTag(pvifs, B_002DFA80);
        }
    } else {
        AddDmaCallTag(pvifs, B_002DF800);
    }
    pvifs->field_0x20 = 1;
    pvifs->AddDmaCnt();
    WriteVifFlush(pvifs);
    AddVifDirect__4VIFSiP2QWi(pvifs, 0x25, B_002DF010, 0);
    pvifs->AddVifBaseOffset(0, 0);
    params[0].v = *(VECTOR3 *)D_002C1F00;
    float ratio = (B_002DDF40.sNearClip + B_002DDF40.sFarClip) / (B_002DDF40.sNearClip - B_002DDF40.sFarClip);
    float scale = B_002DDF40.sNearClip * (1.0f - ratio);
    params[0].w = 1.0f / scale;
    params[1].v = *(VECTOR3 *)D_002C1F10;
    params[1].w = -ratio / scale;
    pvifs->AddVifUnpack(UPK_V4_32, 2, params, 0);
    if (B_003DD490.field_0x3E38 != 0) {
        if (g_2dea4c == (void *)B_002DEA50) {
            bevy_camera_cm_14f768(&B_002DDF40, 1, 0, mat, mat + 4);
        } else {
            bevy_camera_cm_14f768(&B_002DDF40, 2, 0, mat, mat + 4);
        }
    } else {
        MATRIX4 *proj = &B_002DDF40.matClip;
        MATRIX4 *view = &B_002DDF40.mat;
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
    pvifs->AddVifUnpack(UPK_V4_32, 1, B_003DD490.vifParams, 0xA);
    pvifs->AddVifBaseOffset(0x32, 0x1E7);
    pvifs->EndDmaCnt();
    func_0016E1A8(pvifs, forwardedFirst, forwardedSecond);
}
}
