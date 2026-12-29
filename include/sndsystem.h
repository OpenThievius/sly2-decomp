/* SPDX-License-Identifier: GPL-3.0-or-later */
/* SNDSYSTEM, the sound system object (the singleton at g_sndsystem): SndSystem_Construct constructs it, InitSndSystem fills its volume tables,
   LoadSndFromBrx loads its banks and streams, ResetSnd clears it. Its two slot heaps at 0x1C and 0x34 are the emitters' (g_slotheapAmb,
   0x70-byte AMB slots) and the stream emitters' (g_slotheapStreamAmb, 0x3C0-byte slots). A field is here when two functions agree on its
   offset or a method of the class (constructor, loader, reset) touches it; readers listed. C++ only. */
#ifndef SLY2_SNDSYSTEM_H
#define SLY2_SNDSYSTEM_H
#include "types.h"
#include "dl.h"
#include "sw.h"
#include "clq.h"
#include "bytes8.h"
#include "streamamb.h"

/* a 0x40-byte object id: eight 8-byte halves compared by two of their words (OidEqual) */
struct OIDB { BYTES8 q[8]; };

/* a cue of a stream, one of the eight-byte records at SNDENT::data */
struct STREAMCUE {
    /* 0x0 */ s16 delay; /* UpdateStreamCues: the time after the cue before, in sixtieths of a second */
    /* 0x2 */ s16 kind;  /* RunStreamCue: which of SNDSYSTEM::aplo it is for, -1 for none */
    union {
        /* 0x4 */ s32 oid;    /* RunStreamCue hands it to SetSmaGoal */
        /* 0x4 */ f32 closed; /* kind 3: SetAloEyesClosed */
    };
};

/* a stream's entry: LoadSndFromBrx builds the list at SNDSYSTEM::ents, FFindLevel reads one's level */
struct SNDENT {
    OIDB oid;                           /* LoadSndFromBrx stores the picked track's id */
    /* 0x40 */ s32 id;                  /* PsndentFind matches it */
    /* 0x44 */ struct SNDENT *next;
    /* 0x48 */ s32 oidObject;           /* StartStream finds the object whose parts the cues drive by it; -1 for none */
    /* 0x4C */ s32 f4C;                 /* LoadSndFromBrx */
    /* 0x50 */ f32 level;               /* LoadSndFromBrx; FFindLevel returns it */
    /* 0x54 */ s32 count;               /* LoadSndFromBrx: the number of cues */
    /* 0x58 */ struct STREAMCUE *data;  /* LoadSndFromBrx */
};

/* a record of SNDSYSTEM::recs (0x48 bytes): LoadSndFromBrx fills the id, then reads the object id into its first 0x40 bytes */
struct SNDREC {
    u8 unknown_0x0[0x40];
    /* 0x40 */ s32 id;                  /* PsndrecFind matches it */
    /* 0x44 */ struct SNDREC *next;
};

#define SNDFACTOR_PAUSE 2 /* the row of SNDSYSTEM::grid that pauses a bank's stream emitters while it is 0 */

struct SNDSYSTEM {
    /* 0x00 */ s32 field_0x0;           /* SndSystem_Construct clears it */
    /* 0x04 */ s32 field_0x4;           /* SndSystem_Construct clears it */
    u8 unknown_0x8[4];
    /* 0x0C */ void *vtable;            /* SndSystem_Construct */
    /* 0x10 */ s32 field_0x10;          /* SndSystem_Construct clears it */
    /* 0x14 */ s32 field_0x14;          /* ResetSnd clears it */
    /* 0x18 */ s32 nmap;                /* LoadSndFromBrx stores the map's size; ResetSnd sets -1; PsndbankFromImap bounds the index by it */
    /* 0x1C */ SLOTHEAP heapAmb;        /* SndSystem_Construct (0x70-byte slots), ResetSnd; PvAllocAmb, FreeAmb */
    /* 0x34 */ SLOTHEAP heapStreamAmb;  /* SndSystem_Construct (0x3C0-byte slots), ResetSnd; PvAllocStreamAmb, FreeStreamAmb */
    /* 0x4C */ DL dl;                   /* SndSystem_Construct (InitDl, 0x38 = ibDle), ResetSnd (ClearDl) */
    /* 0x58 */ s32 fPaused;             /* UpdateSnd has paused the emitters; InitStreamAmb pauses a new stream emitter while it is set */
    /* 0x5C */ s32 field_0x5C;          /* ResetSnd clears it */
    /* 0x60 */ s32 field_0x60;          /* ResetSnd clears it */
    /* 0x64 */ s32 imix;                /* UpdateSndMix sets it (0 to 2: which of the three mixes is audible); func_001FEED0 draws only while it is 0 */
    /* 0x68 */ s32 field_0x68;          /* SndSystem_Construct and ResetSnd set 3 */
    /* 0x6C */ s32 started;             /* UpdateSndHitFx sets it and schedules the hit-effect callback once; OnSndProgress clears it */
    /* 0x70 */ f32 progress;            /* UpdateSndHitFx reads it (the curves at fitA/fitB are evaluated at it); OnSndProgress stores it */
    /* 0x74 */ s32 field_0x74;          /* ResetSnd hands its address to ReplaceHitFx (a hit-effect slot) */
    u8 unknown_0x78[8];
    /* 0x80 */ CLQ fitA;                /* SndSystem_Construct (FitClq) */
    u8 unknown_0x8C[4];
    /* 0x90 */ CLQ fitB;                /* SndSystem_Construct (FitClq) */
    u8 unknown_0x9C[4];
    /* 0xA0 */ s32 field_0xA0;         /* func_001FDBA8 sets 1 once and schedules func_001FCF88; func_001FCF88 clears it */
    /* 0xA4 */ s32 field_0xA4;         /* func_001FCF88 stores its first argument */
    /* 0xA8 */ OIDB oid;                /* LoadSndFromBrx stores the bank's object id here */
    /* 0xE8 */ s32 bank;                /* LoadSndFromBrx unloads it when the id changes (LoadSndBank loads it) */
    /* 0xEC */ SNDENT *ents;            /* LoadSndFromBrx; PsndentFind, FFindLevel; ResetSnd clears it */
    /* 0xF0 */ SNDREC *recs;            /* LoadSndFromBrx; PsndrecFind, IbankSndrec; ResetSnd clears it */
    /* 0xF4 */ void *amb;               /* LoadSndFromBrx stores the stream object-id header; IbankSndrec compares it; ResetSnd clears it */
    /* 0xF8 */ s32 nbank;               /* LoadSndFromBrx; ResetSnd clears it */
    /* 0xFC */ s32 *banks;              /* LoadSndFromBrx; PsndbankFromImap, IsndbankFromPsndbank */
    /* 0x100 */ s32 *map;               /* LoadSndFromBrx; PsndbankFromImap */
    /* 0x104 */ s32 playbackMode;       /* SetSndPlaybackMode */
    /* 0x108 */ f32 aw[3];              /* UpdateSndMix: the weight of each mix; ResetSnd clears them */
    /* 0x114 */ CLQ clqA;               /* SndSystem_Construct */
    /* 0x120 */ CLQ clqB;               /* SndSystem_Construct */
    /* 0x12C */ CLQ clqC;               /* SndSystem_Construct */
    /* 0x138 */ s32 note;               /* func_001FEED0 steps it at random and pitches its sound by it; ResetSnd clears it */
    /* 0x13C */ f32 grid[8][4];         /* the volume factors, [factor][bank]: InitSndSystem sets all 1.0; SetSndbankVolumeFactor
                                           stores one (factor 2 at 0 pauses the bank's emitters); InitStreamAmb reads grid[2][kind] */
    /* 0x1BC */ f32 volMaster;          /* SetSndbankMasterVolume; InitSndSystem sets 1.0 */
    /* 0x1C0 */ f32 mix[4];             /* each bank's volume, the product of its eight factors in grid: InitSndSystem sets all 1.0;
                                           SetSndbankVolumeFactor recomputes it and hands it to snd_SetMasterVolume (x 1024) */
    /* 0x1D0 */ s32 nstream;           /* LoadSndFromBrx; ResetSnd clears it */
    /* 0x1D4 */ s32 streams[6];         /* LoadSndFromBrx (-1 for unused) */
    u8 unknown_0x1EC[4];
    /* 0x1F0 */ s64 now;                /* InitSndSystem stores the tick count; UpdateStreamAmb */
    /* 0x1F8 */ s64 prev;               /* InitSndSystem stores the tick count; UpdateStreamAmb */
    union {
        s32 field_0x200;                /* SndSystem_Construct clears it; ResetSnd hands its address to SetBasicRef */
        STREAMAMB *pambStream;          /* the current stream's emitter: UpdateSnd, StartStream, StopStream, TStream; SetSndbankVolumeFactor
                                           pauses or continues it with bank 2 */
    };
    union {
        struct {
            s32 cpamb;                  /* ResetSnd clears it; the number of stacked stream emitters (UpdateSnd, UpdateSndMix, QueueStream,
                                           SetSndbankVolumeFactor) */
            union {
                s32 words[8];           /* SndSystem_Construct and ResetSnd clear them */
                STREAMAMB *queue[8];    /* the queue of stream emitters QueueStream fills, UnqueueStream takes one from;
                                           SetSndbankVolumeFactor pauses or continues the first cpamb with bank 1 */
            };
        };
        STREAMAMB *apamb[9];            /* the stack: apamb[cpamb] is the top one (index 0 overlaps the count) */
    };
    union {
        s32 field_0x228;                /* SndSystem_Construct clears it; LoadSndFromBrx and ResetSnd hand its address to SetBasicRef */
        STREAMAMB *pambC;               /* UpdateSnd pauses and continues it with the others; SetSndbankVolumeFactor with bank 0 */
    };
    /* 0x22C */ struct LO *aplo[6];     /* StartStream fills, StopStream releases and clears them (ResetSnd clears them) */
    /* 0x244 */ s32 icue;               /* StartStream clears it; StopStream and UpdateStreamCues step it */
    /* 0x248 */ f32 elapsed;            /* StartStream clears it; UpdateStreamCues */
    /* 0x24C */ f32 total;              /* StartStream clears it; UpdateStreamCues, TStream */
};

/* the offsets retail's readers use (SetSndbankVolumeFactor, InitStreamAmb, UpdateSnd); checked on the PS2 only */
SLY2_OFFSET_CHECK(SNDSYSTEM, grid, 0x13C);
SLY2_OFFSET_CHECK(SNDSYSTEM, mix, 0x1C0);
SLY2_OFFSET_CHECK(SNDSYSTEM, pambStream, 0x200);
SLY2_OFFSET_CHECK(SNDSYSTEM, cpamb, 0x204);
SLY2_OFFSET_CHECK(SNDSYSTEM, queue, 0x208);
SLY2_OFFSET_CHECK(SNDSYSTEM, pambC, 0x228);
SLY2_OFFSET_CHECK(SNDSYSTEM, total, 0x24C);

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
s32 *PsndbankFromImap(SNDSYSTEM *psnd, int imap);
int IbankSndrec(SNDSYSTEM *psnd, void *record);
}
#endif

#endif
