/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The save and memory card objects (src/memcard): SAVE, its three SLOTs (a SAVEDATA blob and the card's MCFILEINFO directory entry),
   and the MEMCARD manager at SAVE+0xFD5C. Fields and their readers are from the memcard functions (InitMemcard, CreateMemcardThread,
   FMemcardThreadValid, FormatMemcard, LoadMemoryCardSaveSlots, SetSaveState, CompareSaves, ConvertMemoryCardDirEntry...). C and C++. */
#ifndef SLY2_MEMCARD_H
#define SLY2_MEMCARD_H
#include "types.h"

/* The save directory's name on the card: the region's prefix, the disc's serial and a suffix. */
#ifdef VERSION_EU
#define SAVE_DIRECTORY_NAME "BESCES-52529YAOTWTD!"
#else
#define SAVE_DIRECTORY_NAME "BASCUS-97316YAOTWTD!"
#endif

#define SAVE_SLOT_COUNT 3
/* the size of a buffer for the path of a file on the card */
#define SAVE_PATH_SIZE 0x50

/* The same entry as the save code keeps it (slot + 0x5408, 0x5C bytes): name, size, our flag bits, then the stamps. */
typedef struct MCFILEINFO {
    /* 0x00 */ char name[0x44];
    /* 0x44 */ s32 size;
    /* 0x48 */ union {
        s32 flags; /* read and written as a word (lw/sw), while the date bytes below land on its upper half */
        struct {
            /* 0x48 */ u8 unknown_0x48[2];
            /* 0x4A */ u8 createMonth;
            /* 0x4B */ u8 createDay;
        };
    };
    /* 0x4C */ u16 createYear;
    /* 0x4E */ u8 createHour;
    /* 0x4F */ u8 createMinute;
    /* 0x50 */ u8 createSecond;
    /* 0x51 */ u8 unknown_0x51;
    /* 0x52 */ u8 modifyMonth;
    /* 0x53 */ u8 modifyDay;
    /* 0x54 */ u16 modifyYear;
    /* 0x56 */ u8 modifyHour;
    /* 0x57 */ u8 modifyMinute;
    /* 0x58 */ u8 modifySecond;
    /* 0x59 */ u8 unknown_0x59[3];
} MCFILEINFO;

/* a pointer to member function as g++ 2.95 stores it (8 bytes), copied as a whole */
typedef struct MCPMF {
    /* 0x0 */ s16 delta; /* reader: MemcardThreadMain adds it to the object's address (g++ 2.95 pointer to member) */
    /* 0x2 */ s16 index;
    /* 0x4 */ int (*pfn)(void *); /* reader: MemcardThreadMain calls it */
} MCPMF;
/* How CreateMemcardThread receives its start callback. The 8-byte constant is passed as one 64-bit value (`.v`); a host's MCPMF
   is 16 bytes (its pointer is 8), so there the argument is the constant's address. */
#ifdef __mips__
typedef s64 MCPMFARG;
#define MCPMF_ARG(constant) ((constant).v)
/* the constant read whole: eight bytes at a 4-byte boundary */
typedef struct MCPMFCONSTANT {
    s64 v;
} __attribute__((packed)) MCPMFCONSTANT;
#else
typedef const MCPMF *MCPMFARG;
#define MCPMF_ARG(constant) ((const MCPMF *)&(constant))
typedef struct MCPMFCONSTANT {
    u8 bytes[16];
} MCPMFCONSTANT;
#endif
typedef struct MEMCARD {
    /* 0x00 */ s32 semaphoreId;
    /* 0x04 */ s32 threadId; /* -1 when there is no thread */
    /* 0x08 */ MCPMF pmf; /* the thread's start callback, 8 bytes copied from a constant */
    /* 0x10 */ s32 busy; /* 0x20 after InitMemcard, 0x21 once the thread is created */
} MEMCARD;

#define SAVEDATA_VALUES_SIZE 0x5400 /* the bytes of the save variables' values, ahead of the layout and checksum */

/* The game save blob; SAVEDATA of SnapshotSaveData (0x5408 bytes). */
#ifdef __cplusplus
struct SAVEPATH;
#endif
typedef struct SAVEDATA {
    union {
        struct {
            /* 0x0000 */ u8 unknown_0x0[SAVEDATA_VALUES_SIZE];
            /* 0x5400 */ s32 nLayout;   /* ValidateSaveData, FSaveDataMatchesLayout: the offset of the last save variable */
            /* 0x5404 */ s32 nChecksum; /* the same: the sum of the save variables' records */
        };
        u8 b[0x5408]; /* the byte view SnapshotSaveData indexes by a variable's offset */
    };
#ifdef __cplusplus
    /* Setters of one save variable (gamesave.h defines them). They never read `this`
       (docs/contributing/exceptions.md, "save-data member helper"). */
    inline void SetInt(SAVEPATH *path, s32 number); // this-ok: lone lui %hi(g_savedata) before the CRef copy
    inline void SetBool(SAVEPATH *path, s32 fBool); // this-ok: same
    inline void SetFloat(SAVEPATH *path, f32 number); // this-ok: same
#endif
} SAVEDATA;

/* a file's descriptor and the bytes its last call moved */
typedef struct OpenCardFile {
    int fd;
    int byteCount;
} OpenCardFile;

/* A save slot: the blob and the memory card's directory entry for its file. */
typedef struct SAVESLOT {
    /* 0x0000 */ SAVEDATA data;
    /* 0x5408 */ MCFILEINFO info;
} SAVESLOT;

/* The save/memory card state machine object (0xFD6C+ bytes; its memory card manager sits at 0xFD5C). */
typedef struct SAVE {
    /* 0x0000 */ s32 port;
    /* 0x0004 */ s32 slot;
    /* 0x0008 */ s32 state; /* SetSaveState's state */
    /* 0x000C */ s32 cardState; /* PollMemoryCard and LoadMemoryCardSaveSlots's result: 1 none, 2 unformatted, 3 formatted, 4, 5 */
    /* 0x0010 */ f32 tStamp; /* the time of the last state change */
    /* 0x0014 */ f32 tNext;
    /* 0x0018 */ s32 cardType;
    /* 0x001C */ s32 cFree;
    /* 0x0020 */ s32 formatted;
    /* 0x0024 */ SAVESLOT aslot[SAVE_SLOT_COUNT];
    /* 0xFD50 */ SAVESLOT *pslotCur;
    /* 0xFD54 */ SAVESLOT *pslotNewest;
    /* 0xFD58 */ SAVESLOT *pslotInit;
    /* 0xFD5C */ MEMCARD mc;
} SAVE;

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void BuildSlotFilePath(SAVE *save, SAVESLOT *slot, char *path);
void SetSaveState(SAVE *save, int state);
void StartBackgroundJob(MEMCARD *card, MCPMFARG startCallback);
void WaitForBackgroundJob(MEMCARD *card);
}
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void func_001ABD40(SAVE *save);
}
#endif

#endif
