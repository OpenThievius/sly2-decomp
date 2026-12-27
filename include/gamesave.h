/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The game's save data, one static blob at 0x3D4A60 (B_003D4A60): the SAVEDATA of memcard.h (0x5408 bytes). Retail passes its address to
   the save-variable readers (RefGetGameSaveValue, PvFindSaveVar, NPercentCompleteSaveData, ApplyOptionsFromSave) and SnapshotSaveData
   copies it whole. Sources used to declare it as SAVE, GS, int, int[] or char[] by hand; one declaration here, C and C++. */
#ifndef SLY2_GAMESAVE_H
#define SLY2_GAMESAVE_H
#include "memcard.h"

#ifdef __cplusplus
extern "C" SAVEDATA B_003D4A60;
#else
extern SAVEDATA B_003D4A60;
#endif

#ifdef __cplusplus
#include "cref.h"
struct SAVEVARS;
/* the value the save variable's path names in this save: with the world's save variables, or with the ones given */
extern "C" CRef RefGetGameSaveValue(SAVEPATH *path, SAVEDATA *data);
extern "C" CRef RefGetSaveValue(SAVEVARS *psavevars, SAVEPATH *path, SAVEDATA *data);
extern "C" CRef RefSetGameSaveValue(SAVEPATH *, const CRef &, SAVEDATA *);

/* Stores one value through a save variable's path. The value comes by value: the caller's CRef is copied (the copy constructor's call)
   and the copy goes to RefSetGameSaveValue, whose result is dropped. PAL hands the setter's own `this` on: its code keeps the whole
   address across the calls. */
#ifdef VERSION_EU
static inline void SetOwnSaveValue(SAVEPATH *path, CRef value, SAVEDATA *save)
{
    RefSetGameSaveValue(path, value, save);
}
#define SET_GAME_SAVE_VALUE(path, value) SetOwnSaveValue(path, value, this)
#else
static inline void SetGameSaveValue(SAVEPATH *path, CRef value)
{
    RefSetGameSaveValue(path, value, &B_003D4A60);
}
#define SET_GAME_SAVE_VALUE(path, value) SetGameSaveValue(path, value)
#endif

/* The setters of SAVEDATA (memcard.h): a tagged value is built and stored through the save variable's path. On US `this` is unused
   on purpose and the global is addressed directly: AGENTS.md "save-data member helper". PAL passes `this` (above). SetBool stores its
   argument as it comes: a caller with an integer passes `n != 0`. */
inline void SAVEDATA::SetInt(SAVEPATH *path, s32 number)
{
    CRef value;
    value.m_tagk = TAGK_S32;
    value.m_tag.m_n = number;
    SET_GAME_SAVE_VALUE(path, value);
}

inline void SAVEDATA::SetBool(SAVEPATH *path, s32 fBool)
{
    CRef value;
    value.m_tagk = TAGK_Bool;
    value.m_tag.m_bool = fBool;
    SET_GAME_SAVE_VALUE(path, value);
}

inline void SAVEDATA::SetFloat(SAVEPATH *path, f32 number)
{
    CRef value;
    value.m_tagk = TAGK_F32;
    value.m_tag.m_g = number;
    SET_GAME_SAVE_VALUE(path, value);
}
#endif
#endif
