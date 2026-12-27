// SPDX-License-Identifier: GPL-3.0-or-later
// Starting the game from a save, applying the save's options once it is loaded, and the module's static initializer.
// Retail 0X165E38-0X166270: one source file, its end from the constructor list (config/us/whole_files.tsv).
#include "splicesizes.h"
#include "sly2.h"
#include "gamesave.h"
#include "m2c_macros.h"
#include "cref.h"
#include "sw.h"
#include "jobmgr.h"
#include "job.h"

#define STATIC_INIT_PRIORITY 0xFFFF // the priority of a static constructor that names none
#define OID_NEW_GAME_RESTART 0x62F  // the task a new game restarts at

struct EPISODEDESC;

extern SW B_003DD490;

extern JOBMGR B_002DEB30;

extern char B_003DA530;

extern char RO_002A3828;

extern SAVEDATA *g_2deb4c;

extern "C" CRef RefGetGameSaveValue(SAVEPATH *, SAVEDATA *);

extern "C" int CGc_FFindScreen(void *);

extern "C" void StoreAudioModeInSave();

extern "C" void func_001DD888(void *);

extern "C" EPISODEDESC *PdescFromEpisode(s32);

extern "C" void RequestTransition(SW *, void *, int, int, int, int);

static inline float GetSaveFloat(SAVEPATH *path, SAVEDATA *psave)
{
    return RefGetGameSaveValue(path, psave).m_tag.m_g;
}

static inline int GetSaveInt(SAVEPATH *path, SAVEDATA *psave)
{
    return RefGetGameSaveValue(path, psave).m_tag.m_n;
}

#ifdef VERSION_EU
extern "C" void ApplyLanguageFromSave(SAVEDATA *); /* a save's language takes effect before the transition */
#endif

extern "C" void StartGameFromSave(SAVEDATA *psave)
{
    float saveDt = GetSaveFloat(B_003DD490.psavepathDt, psave);
    if (CGc_FFindScreen(&B_003DA530) && saveDt == 0.0f) {
        StoreAudioModeInSave();
        func_001DD888(&B_003DA530);
        return;
    }
    if (saveDt == 0.0f) {
        g_2deb4c = psave;
#ifdef VERSION_EU
        ApplyLanguageFromSave(psave);
#endif
        B_002DEB30.oidJob = -1;
        B_002DEB30.oidTask = -1;
        B_002DEB30.oidRestart = OID_NEW_GAME_RESTART;
        RequestTransition(&B_003DD490, PdescFromEpisode(0), OID_SPAWN_DEFAULT, -1, 0x48, -1);
        return;
    }
#ifdef VERSION_EU
    g_2deb4c = psave;
    ApplyLanguageFromSave(psave);
#endif
    B_002DEB30.oidJob = -1;
    B_002DEB30.oidTask = -1;
    B_002DEB30.oidRestart = -1;
#ifndef VERSION_EU
    g_2deb4c = psave;
#endif
    int episode = GetSaveInt(B_003DD490.psavepathEpisodeCurrent, psave);
    void *pdesc = PdescFromEpisode(episode);
    SAVEPATH *ppath = B_003DD490.apsavepathEpisodePercent[episode];
    int percent = 0;
    if (ppath != 0)
        percent = GetSaveInt(ppath, psave);
    if (percent >= 100 || pdesc == 0)
        pdesc = &RO_002A3828;
    RequestTransition(&B_003DD490, pdesc, OID_SPAWN_DEFAULT, -1, 0x40, -1);
}

extern "C" void ApplyOptionsFromSave(SAVEDATA *);

extern "C" void ApplyPendingSave()
{
    if (g_2deb4c != 0) {
        B_003D4A60 = *g_2deb4c;
        g_2deb4c = 0;
        StoreAudioModeInSave();
        ApplyOptionsFromSave(&B_003D4A60);
    }
}

extern "C" {
s32 StartBootQueue(s32 *);

extern s32 B_002E1E88;

void RestartBootQueue(void) {
    StartBootQueue(&B_002E1E88);
}
}

extern "C" {
s32 CreateSlotheapSwAlign(s32 *, s32, s32, s32); /* extern */

extern s32 B_002DD2E0;

extern s32 B_002DD2E4;

extern s32 B_002DD2E8;

extern s32 B_002DD2EC;

extern s32 B_002DD2F0;

extern s32 B_002DD2F4;

extern s32 B_004520A8;

extern s32 B_004520D0;

extern s32 B_004520F8;

extern s32 B_00452120;

extern s32 B_00452148;

extern s32 B_00452170;

// The static initializer: counts this module in as a user of each script node heap; the first user creates the heap.
void StaticInitSlotheaps_166118(s32 initialize, s32 priority) {
    if ((priority == STATIC_INIT_PRIORITY) && (initialize != 0)) {
        if (++B_002DD2E0 == 1) {
            CreateSlotheapSwAlign(&B_004520A8, PAIR_SIZE, 0x2000, 0x10);
        }
        if (++B_002DD2E4 == 1) {
            CreateSlotheapSwAlign(&B_004520D0, VARB_SIZE, 0x800, 0x10);
        }
        if (++B_002DD2E8 == 1) {
            CreateSlotheapSwAlign(&B_004520F8, FRAME_SIZE, 0x200, 0x10);
        }
        if (++B_002DD2EC == 1) {
            CreateSlotheapSwAlign(&B_00452120, PROC_SIZE, 0x800, 0x10);
        }
        if (++B_002DD2F0 == 1) {
            CreateSlotheapSwAlign(&B_00452148, SIDEBAG_SIZE, 0xC8, 0x10);
        }
        if (++B_002DD2F4 == 1) {
            CreateSlotheapSwAlign(&B_00452170, METHOD_SIZE, 0x100, 0x10);
        }
    }
}
}

extern "C" {

void func_00166250(void) {
    StaticInitSlotheaps_166118(1, STATIC_INIT_PRIORITY);
}
}
