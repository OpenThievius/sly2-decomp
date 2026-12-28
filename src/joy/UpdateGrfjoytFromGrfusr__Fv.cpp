// SPDX-License-Identifier: GPL-3.0-or-later
// Flag and routing names: source:sly1-decomp UpdatePadRouting.
#define PAD_SELECT_MENU 0x1
#define PAD_SELECT_SCENE 0x2
#define PAD_SELECT_NONE_MASK 0xC
#define PAD_ROUTING_CAMERA 1
#define PAD_ROUTING_PLAYER 2
#define PAD_ROUTING_SCREENS 4
#define PAD_BUTTONS_ALL 0xFFFF

extern int g_grfPadSelect; // the pad-select flags
extern int B_002E0CBC; // the main controller's JOY::grfbtnHeld
extern int g_2dfbc0;   // the routing

// Chooses which readers see the controller from the pad-select flags. When the player loses it, every button counts as held, so
// that none reads as newly pressed when he gets it back.
void UpdateGrfjoytFromGrfusr(void)
{
    int flags = g_grfPadSelect;
    if (flags & 0x10)
        g_2dfbc0 = PAD_ROUTING_CAMERA | PAD_ROUTING_SCREENS;
    else if (flags & PAD_SELECT_NONE_MASK)
        g_2dfbc0 = 0;
    else if (flags & PAD_SELECT_MENU)
        g_2dfbc0 = PAD_ROUTING_CAMERA | PAD_ROUTING_SCREENS;
    else if (flags & PAD_SELECT_SCENE)
        g_2dfbc0 = PAD_ROUTING_SCREENS;
    else
        g_2dfbc0 = PAD_ROUTING_CAMERA | PAD_ROUTING_PLAYER | PAD_ROUTING_SCREENS;
    if (!(g_2dfbc0 & PAD_ROUTING_PLAYER)) B_002E0CBC = PAD_BUTTONS_ALL;
}
