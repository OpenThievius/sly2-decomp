// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "cref.h"
extern "C" {
extern SW B_003DD490;
extern char B_003DA530[], RO_002A3828[];
extern sptr g_2deb4c;
CRef RefGetGameSaveValue(SAVEPATH *, void *);
int CGc_FFindScreen(void *);
void StoreAudioModeInSave(void);
void func_001DD888(void *);
void *PdescFromEpisode(int);
void RequestTransition(SW *, void *, int, int, int, int);
}
extern struct CAMERAFOLLOW { u8 unknown_0x0[0x10]; s32 oidJob; s32 oidTask; s32 oidRestart; } B_002DEB30;
extern "C" void StartGameFromSave(void *save)
{
    SW *sw = &B_003DD490;
    float dt = RefGetGameSaveValue(sw->psavepathDt, save).m_tag.m_g;
    if (CGc_FFindScreen(B_003DA530) != 0) {
        if (dt == 0.0f) {
            StoreAudioModeInSave();
            func_001DD888(B_003DA530);
            return;
        }
    } else if (dt == 0.0f) {
        g_2deb4c = (sptr)save;
        B_002DEB30.oidJob = -1;
        B_002DEB30.oidTask = -1;
        B_002DEB30.oidRestart = 0x62F;
        RequestTransition(sw, PdescFromEpisode(0), 0x189, -1, 0x48, -1);
        return;
    }
    B_002DEB30.oidRestart = -1;
    g_2deb4c = (sptr)save;
    B_002DEB30.oidJob = -1;
    B_002DEB30.oidTask = -1;
    int episode = RefGetGameSaveValue(sw->psavepathEpisodeCurrent, save).m_tag.m_n;
    int percent = 0;
    void *desc = PdescFromEpisode(episode);
    SAVEPATH *path = sw->apsavepathEpisodePercent[episode];
    if (path != 0)
        percent = RefGetGameSaveValue(path, save).m_tag.m_n;
    if (percent >= 100 || desc == 0)
        desc = RO_002A3828;
    RequestTransition(sw, desc, 0x189, -1, 0x40, -1);
}
