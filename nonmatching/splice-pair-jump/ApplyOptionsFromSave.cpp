// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "gsenv.h"
#include "sw.h"
extern "C" {
CRef RefGetGameSaveValue(SAVEPATH *, void *);
void SetSndPlaybackMode(void *, int);
void SetSndbankVolumeFactor(void *, int, int, float);
void func_001A2BD0(int);
int func_001A2C98(void);
unsigned int func_0023E1C8(float);
extern SW B_003DD490;
extern char B_003DD040[];
extern int B_003DD050;
extern DBUFF B_002DEB80;
static inline int GetSaveInt(SAVEPATH *path, void *save)
{
    CRef ref = RefGetGameSaveValue(path, save);
    return ref.m_tag.m_n;
}
static inline float GetSaveFloat(SAVEPATH *path, void *save)
{
    CRef ref = RefGetGameSaveValue(path, save);
    return ref.m_tag.m_g;
}
void ApplyOptionsFromSave(void *save)
{
    if (B_003DD490.psavepathLang != 0) {
        if (func_001A2C98() >= 2)
            func_001A2BD0(GetSaveInt(B_003DD490.psavepathLang, save));
    }
    if (B_003DD490.psavepathMixerMode != 0)
        SetSndPlaybackMode(B_003DD040, GetSaveInt(B_003DD490.psavepathMixerMode, save));
    if (B_003DD490.psavepathMusicVolume != 0)
        SetSndbankVolumeFactor(B_003DD040, 1, 1, 1.0f - GetSaveFloat(B_003DD490.psavepathMusicVolume, save));
    if (B_003DD490.psavepathEffectsVolume != 0) {
        SetSndbankVolumeFactor(B_003DD040, 0, 1, 1.0f - GetSaveFloat(B_003DD490.psavepathEffectsVolume, save));
        SetSndbankVolumeFactor(B_003DD040, 3, 1, 1.0f - GetSaveFloat(B_003DD490.psavepathEffectsVolume, save));
    }
    if (B_003DD490.psavepathUseHeadset != 0)
        B_003DD050 = GetSaveInt(B_003DD490.psavepathUseHeadset, save);
    if (B_003DD490.psavepathDxScreenCenter != 0) {
        float g = GetSaveFloat(B_003DD490.psavepathDxScreenCenter, save);
        DBUFF *regs = &B_002DEB80;
        u64 field = func_0023E1C8(g + 636.0f) & 0xFFF;
        regs->disp[1].displayValue = (regs->disp[1].displayValue & ~(u64)0xFFF) | field;
        regs->disp[0].displayValue = (regs->disp[0].displayValue & ~(u64)0xFFF) | field;
    }
    if (B_003DD490.psavepathDyScreenCenter != 0) {
        float g = GetSaveFloat(B_003DD490.psavepathDyScreenCenter, save);
        DBUFF *regs = &B_002DEB80;
        u64 field = func_0023E1C8(g + 50.0f) & 0x7FE;
        regs->disp[1].displayValue = (regs->disp[1].displayValue & ~(u64)0x7FF000) | (field << 12);
        regs->disp[0].displayValue = (regs->disp[0].displayValue & ~(u64)0x7FF000) | (field << 12);
    }
}
}
