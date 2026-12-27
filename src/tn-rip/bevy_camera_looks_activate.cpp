#include "sly2.h"
#include "cplcy.h"
extern "C" {
extern QW g_2a2dd0;
void ActivateCplcy(void *, int, int);
void SetCmNearClip(CM *pcm, f32 sNearClip);
void SetCmFov(CM *pcm, f32 radFov);
int func_0012DC18(int, int, int, int, int, QW);
}
extern "C" void bevy_camera_looks_activate(CPCLOSE *pcpclose, int focusObj, int xf)
{
    ActivateCplcy(pcpclose, focusObj, xf);
    pcpclose->xf = xf;
    SetCmNearClip(&B_002DDF40, 25.0f);
    SetCmFov(&B_002DDF40, 1.15f);
    pcpclose->lookat = func_0012DC18(pcpclose->active, pcpclose->xf, 1, 8, 3, g_2a2dd0);
    pcpclose->tJiggle = -1.0f;
}
