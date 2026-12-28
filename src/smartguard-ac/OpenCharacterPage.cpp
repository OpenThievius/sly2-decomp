#include "pausemenu.h"
#include "sw.h"
#include "sly.h"
#include "murray.h"
#include "bentley.h"
#include "lo.h"

extern char g_jobmgr;
extern SW g_sw;
extern PAUSEMENU g_pausemenu;
extern PAUSELABELS D_002C01D0, D_002C01F0, D_002C0210;

extern "C" {
struct JOBMGR;
void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg);
struct PO;
PO *PpoSwFocusBase(SW *psw);
int CidGetBasic(BASIC *pbasic);
}

/* an item's pfnActivate: pushes the page of the character the player controls */
void OpenCharacterPage(PAUSEITEM *pitem)
{
    bevy_camera_follow_activity((JOBMGR *)&g_jobmgr, 0x29, 0);
    BASIC *ppoFocus = PpoSwFocusBase(&g_sw);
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
    PauseMenu_Push(&g_pausemenu, 0, 0, 0, plabels);
    if (pitem != 0)
        pitem->grf |= PAUSEITEMF_KeepOpen;
}
