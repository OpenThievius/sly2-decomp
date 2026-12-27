#include "pausemenu.h"
#include "sw.h"
#include "sly.h"
#include "murray.h"
#include "bentley.h"

extern char B_002DEB30;
extern SW B_003DD490;
extern PAUSEMENU B_003D9ED0;
extern PAUSELABELS D_002C01D0, D_002C01F0, D_002C0210;

extern "C" {
void bevy_camera_follow_activity(void *, int, int);
void *PpoSwFocusBase(SW *);
int CidGetBasic(void *);
void PauseMenu_Push(PAUSEMENU *, int, PAUSEITEM *, BLOT *, PAUSELABELS *);
}

/* an item's pfnActivate: pushes the page of the character the player controls */
void func_001B0740(PAUSEITEM *pitem)
{
    bevy_camera_follow_activity(&B_002DEB30, 0x29, 0);
    void *ppoFocus = PpoSwFocusBase(&B_003DD490);
    int cid = CidGetBasic(ppoFocus);
    PAUSELABELS *plabels;
    switch (cid) {
    case CID_SLY:
        plabels = &D_002C01D0;
        break;
    case CID_BENTLEY:
        plabels = &D_002C01F0;
        break;
    case CID_MURRAY:
        plabels = &D_002C0210;
        break;
    default:
        return;
    }
    PauseMenu_Push(&B_003D9ED0, 0, 0, 0, plabels);
    if (pitem != 0)
        pitem->grf |= PAUSEITEMF_KeepOpen;
}
