/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "menu.h"
extern "C" void Menu_SetDialog(MENU *, int, int);
extern "C" void Menu_ClearDialog(MENU *menu) { Menu_SetDialog(menu, MENUDIALOG_None, -1); }
