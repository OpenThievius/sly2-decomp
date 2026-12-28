// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "titlemenu.h"
#include "pausemenu.h"
#include "ub_light_api.h"
#include "job.h"

extern "C" void RequestTransition(SW *sw, void *level, int spawnId, int spawnParentId, unsigned flags, int blotId);
extern "C" SW B_003DD490;

struct LANGUAGEMENU;

/* The argument is the PAUSEITEM chosen on the language page; its citemSub is the language. */
extern "C" void SelectLanguage(LANGUAGEMENU *menu)
{
    PAUSEITEM *item = (PAUSEITEM *)menu;
#ifdef VERSION_EU
    func_001A2BD0(g_languageChosen = item->citemSub);
    RequestTransition(&B_003DD490, 0, OID_SPAWN_DEFAULT, -1, 0, -1);
#else
    func_001A2BD0(item->citemSub);
    RequestTransition(&B_003DD490, 0, OID_SPAWN_DEFAULT, -1, 1, -1);
#endif
}
