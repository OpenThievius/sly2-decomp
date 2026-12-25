/* SPDX-License-Identifier: GPL-3.0-or-later */
/* MEMCARDMENU, the memory card menu (retail's B_002E6550, 0x90 bytes before the SAVE at 0x2E65E0): the menu base class' fields
   (Menu_Construct, Menu_PostLoad, Menu_ResetState, 0x0 to 0x20 and 0x24 to 0x2C) and the card menu's own state words. Names are
   ours, from the MemcardMenu_* functions: state is MemcardMenu_SetState's (MemcardMenu_KindOfState sorts it), phase and its time
   are SetMemoryCardDisplayMode's, dir and its time MemcardMenu_SetDir's. Several sources used to declare their own prefix of it (a
   `struct MENU { char pad[0x44]; int phase; }`). C++ only. */
#ifndef SLY2_MEMCARDMENU_H
#define SLY2_MEMCARDMENU_H
#include "types.h"
#include "menu.h"

/* the memory card menu: a MENU (menu.h: the controller at 0x10, the object id at 0x20, the blot of the menu at 0x24, the stick direction at 0x28 and its time at 0x2C)
   with the card menu's own state after the base class' 0x40 bytes. The blot it waits for is the BLOT of blot.h (what a flat MENUOBJECT used to stand for). C++ only. */
struct MEMCARDMENU : MENU {
    /* 0x40 */ s32 state;      /* MemcardMenu_SetState's, -1 when none: MemcardMenu_Construct, MemcardMenu_PostLoad, MemcardMenu_KindOfState */
    /* 0x44 */ s32 phase;      /* SetMemoryCardDisplayMode (SetSaveState and UpdateSave read it); MemcardMenu_Update */
    /* 0x48 */ f32 tPhase;     /* the time phase last changed: SetMemoryCardDisplayMode */
    /* 0x4C */ s32 mode;       /* MemcardMenu_Update's follow-up after a save (1 restart the boot queue, 2 close the pause menu, 3) */
};
#if defined(__mips__)
SLY2_SIZE_CHECK(MEMCARDMENU, 0x50);
SLY2_OFFSET_CHECK(MEMCARDMENU, state, 0x40);
SLY2_OFFSET_CHECK(MEMCARDMENU, mode, 0x4C);
#endif

#endif
