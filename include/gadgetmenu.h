/* SPDX-License-Identifier: GPL-3.0-or-later */
/* GADGETMENU, the gadget menu object (g_gadgetmenu: a MENU built by Menu_Construct), and
   GADGETMENUENTRY: one row of the gadget menu's pages (g_agadgetmenuSly, g_agadgetmenuBentley, g_agadgetmenuMurray), 0x20 bytes, as GadgetMenu_SetPage and
   GadgetMenu_SelectGadget read them (the labels the blot plays at 4 to 0x10, the two floats SetPage adds at 0x14 and 0x18, flags at
   0x1C: GADGETMENUFLAG) and the splice-gc-wipe code steps through them (the id at 0). Fields from the sources of
   src/game-stepguard/ (GadgetMenu_SetPage, _SelectGadget, _Update, _InitPage, _RefreshFlags, _PgmeFind, _DrawSlotLabels,
   GetGadgetMenuText). The pages are defined in src/data. C++ only. */
#ifndef SLY2_GADGETMENU_H
#define SLY2_GADGETMENU_H
#include "types.h"
#include "menu.h"

/* GADGETMENUENTRY::flags */
enum GADGETMENUFLAG {
    GADGETMENUFLAG_Equippable = 1, /* GadgetMenu_Update puts it on a button only when set */
    GADGETMENUFLAG_OnSale = 2,
    GADGETMENUFLAG_Acquired = 4,
};

typedef struct GADGETMENUENTRY {
    /* 0x00 */ s32 id;           /* the gadget the row stands for (GadgetMenu_PgmeFind compares it) */
    /* 0x04 */ s32 labels[3];    /* the blot labels of a row: [0] on sale, [1] acquired, [2] selected (GadgetMenu_SelectGadget) */
    /* 0x10 */ s32 labelCur;     /* the label it shows now, -1 for none: SelectGadget changes it, SetPage resets it (the data names it link) */
    /* 0x14 */ f32 x;            /* where the row is on screen: GadgetMenu_DrawSlotLabels draws a slot's text there */
    /* 0x18 */ f32 y;
    /* 0x1C */ s32 flags;        /* GADGETMENUFLAG bits */
} GADGETMENUENTRY;

/* the gadget menu: a MENU (menu.h: the controller at 0x10, the object id and blot at 0x20 and 0x24, the dialog kind and argument at 0x30 and 0x38) with its page state
   after the base class' 0x40 bytes. GadgetMenu_SetPage calls the menu's slots 10 and 11 as virtuals, the blot's through BLOT. C++ only. */
struct GADGETMENU : MENU {
    /* 0x40 */ s32 page;         /* GadgetMenu_SetPage: -1 closed, else 0 to 2 */
    /* 0x44 */ f32 tPage;        /* the real time the page changed: GadgetMenu_SetPage */
    /* 0x48 */ s32 gadget;       /* the selected gadget, -1 for none: GadgetMenu_SelectGadget */
    /* 0x4C */ s32 cgme;         /* the number of rows of agme */
    /* 0x50 */ GADGETMENUENTRY *agme;
};
#if defined(__mips__)
SLY2_SIZE_CHECK(GADGETMENU, 0x54);
SLY2_OFFSET_CHECK(GADGETMENU, page, 0x40);
SLY2_OFFSET_CHECK(GADGETMENU, agme, 0x50);
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
GADGETMENUENTRY *GadgetMenu_PgmeFind(GADGETMENU *menu, int id);
}
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void GadgetMenu_SelectGadget(GADGETMENU *menu, int gadget);
}
#endif

#endif
