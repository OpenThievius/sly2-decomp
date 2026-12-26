/* SPDX-License-Identifier: GPL-3.0-or-later */
/* TITLEMENU, the title screen's menu (retail's B_003DA530): a MENU (menu.h) with no fields of its own on US. PAL adds two requests the
   menu waits on, and asks for the language before the title when there is a choice and no save. Names are ours, from what PAL's
   functions do (the PAL addresses are given: US has no counterpart). C++ only. */
#ifndef SLY2_TITLEMENU_H
#define SLY2_TITLEMENU_H
#include "types.h"
#include "menu.h"

struct TITLEMENU : MENU {
#ifdef VERSION_EU
    /* 0x40 */ s32 fLaunchDemo;      /* main: start the other game's demo from the disc; the memory card menu sets it */
    /* 0x44 */ s32 fNewGamePending;  /* TitleMenu_Update sets it while the memory card menu is up; StartNewGame and the show and hide functions clear it */
    u8 unknown_0x48[0x8];
#endif
};
#if defined(__mips__) && defined(VERSION_EU)
SLY2_SIZE_CHECK(TITLEMENU, 0x50);
#endif

extern "C" TITLEMENU B_003DA530;

#ifdef VERSION_EU
extern "C" {
extern s32 g_languageChosen;                                  /* 0x2CA958: SelectLanguage's choice, -1 before it */
int FTitleMenuNeedsLanguage(TITLEMENU *menu);                 /* 0x1DDB68 */
void TitleMenu_OpenLanguageMenu(TITLEMENU *menu);             /* 0x1DDFB8 */
void TitleMenu_LaunchDemo(TITLEMENU *menu);                   /* 0x1DE148: does not return */
}
#endif
#endif
