/* SPDX-License-Identifier: GPL-3.0-or-later */
/* MENU, the menus' base class (Menu_Construct, Menu_PostLoad, Menu_ResetState, Menu_SetDialog, Menu_Update; the job, shop, title,
   gadget, memory card and pause-menu-launching menus derive from it). A BASIC (vtable at 0xC, 0x10 bytes) with the controller, the
   object id of its blot and the blot, the direction the stick last pressed and the dialog. Its virtuals start at slot 7 (the
   callers show slots 10, 11 and 14). Names are ours, from what the readers do. MENUVIEW is the flat view of the same 0x40 bytes
   for C sources and for the constructors, which store the class's vtable by hand (as BLOTVIEW does for BLOT). */
#ifndef SLY2_MENU_H
#define SLY2_MENU_H
#include "types.h"
#ifdef __cplusplus
#include "lo.h"
#endif

struct JOY;
struct BLOT;

/* MENU::dialogKind, Menu_SetDialog's second argument: a question stays until it is answered, a notice times out */
enum MENUDIALOG { MENUDIALOG_None = -1, MENUDIALOG_Question = 0, MENUDIALOG_Notice = 1 };

/* sound effect ids the menus pass to NewEmitter */
enum MENUSFX { MENUSFX_Buy = 0x29, MENUSFX_Equip = 0x34, MENUSFX_Move = 0x35, MENUSFX_Refuse = 0x36 };

typedef struct MENUVIEW {
    /* 0x00 */ void *pframe;      /* BASIC::pframe: Menu_Construct clears it */
    /* 0x04 */ void *psidebag;    /* BASIC::psidebag: Menu_Construct clears it */
    u8 unknown_0x8[0x4];
    /* 0x0C */ void *vtable;      /* the constructors store the class's table (Shop/Job/Title/Gadget/Menu52D_Construct) */
    /* 0x10 */ struct JOY *pjoy;  /* TitleMenu_Update, JobMenu_Update, ShopMenu_Update, MemcardMenu_Update read the controller here */
    u8 unknown_0x14[0xC];
    /* 0x20 */ s32 oid;           /* Menu_Construct sets -1, the constructors their own id; Menu_PostLoad finds the blot by it */
    /* 0x24 */ struct BLOT *pblot; /* Menu_PostLoad (PloFindSwObject kind 5), Menu_Reset clears it, every menu's Update tests it */
    /* 0x28 */ s32 direction;     /* Menu_ResetState sets -1; the *_SetDirection functions */
    /* 0x2C */ f32 tDirection;    /* the real time direction last changed: the *_SetDirection functions, Menu_ResetState */
    /* 0x30 */ s32 dialogKind;    /* Menu_SetDialog: -1 none; ShopMenu_Update */
    /* 0x34 */ f32 tDialogEnd;    /* Menu_SetDialog, Menu_Update */
    /* 0x38 */ s32 dialogArg;     /* Menu_SetDialog; GetShopInfoText reads it as a string id */
    u8 unknown_0x3C[0x4];
} MENUVIEW;

#ifdef __cplusplus
/* keeps a list's row index between two bounds */
static inline int ClampRow(int irow, int irowMin, int irowMax)
{
    if (irow < irowMin)
        return irowMin;
    if (irow > irowMax)
        return irowMax;
    return irow;
}

struct MENU : BASIC {
    virtual void Slot7() SLY2_HOST_TRAP
    virtual void Slot8() SLY2_HOST_TRAP
    virtual void SetFocus(int fFocus, struct MENU *pmenuOther) SLY2_HOST_TRAP /* 9: CGc_UpdateTop calls it with 0 when the menu loses the top of the screen list and 1 when it gains it, and the menu on the other side of the change */
    virtual void Slot10() SLY2_HOST_TRAP             /* 10: the menu's Open? JobMenu_SetPage and ShopMenu_SetPage call it when the first page opens, Menu52D_Show and TitleMenu_Show before the blot's select */
    virtual void Slot11() SLY2_HOST_TRAP             /* 11: the matching close: SetPage's page -1, Menu52D_Hide, TitleMenu_Hide */
    virtual void Slot12() SLY2_HOST_TRAP
    virtual void Slot13() SLY2_HOST_TRAP
    virtual void Slot14(s32 selector) SLY2_HOST_TRAP /* 14: SetPage ends with it, passing -1 */
    virtual void Slot15() SLY2_HOST_TRAP
    virtual void Slot16() SLY2_HOST_TRAP
    /* 0x10 */ struct JOY *pjoy;
    u8 unknown_0x14[0xC];
    /* 0x20 */ s32 oid;
    /* 0x24 */ struct BLOT *pblot;
    /* 0x28 */ s32 direction;
    /* 0x2C */ f32 tDirection;
    /* 0x30 */ s32 dialogKind;
    /* 0x34 */ f32 tDialogEnd;
    /* 0x38 */ s32 dialogArg;
    u8 unknown_0x3C[0x4];
};
#if defined(__mips__)
SLY2_SIZE_CHECK(MENU, 0x40);
SLY2_OFFSET_CHECK(MENU, pjoy, 0x10);
SLY2_OFFSET_CHECK(MENU, pblot, 0x24);
SLY2_OFFSET_CHECK(MENU, dialogArg, 0x38);
#endif
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void Menu_ClearDialog(MENU *menu);
void Menu_UpdateStick(MENU *pthis);
}
#endif

#endif
