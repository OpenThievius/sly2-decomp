/* SPDX-License-Identifier: GPL-3.0-or-later */
/* AMB, an ambient sound emitter (0x70 bytes; NewEmitter allocates it, InitAmbBase and InitAmb build it). The local struct under
   this name in each sound source (a vtable pointer after pad[0xC], a different slice of fields each time) is replaced by this one.
   A field is here when a matched function reads it at that offset; readers listed. C++ only. */
#ifndef SLY2_AMB_H
#define SLY2_AMB_H
#include "types.h"
#include "dl.h"

struct LO;

/* bits of AMB::grf: the changes and requests UpdateAmb has still to act on */
#define AMB_GRF_START 0x1
#define AMB_GRF_PAUSE 0x2
#define AMB_GRF_CONTINUE 0x4
#define AMB_GRF_STOP 0x8
#define AMB_GRF_VOLUME 0x10
#define AMB_GRF_PAN 0x20
#define AMB_GRF_PITCH 0x40
#define AMB_GRF_POSITIONAL 0x200     /* the volume and pan follow a position */
#define AMB_GRF_PARAMS 0x1F0         /* the changed parameters UpdateAmb passes on together */
#define AMB_GRF_ALL 0x1FFF
#define AMB_GRF_REQUESTS 0x7F        /* start, pause, continue, stop and the changes of volume, pan and pitch */

#define AMB_VOLUME_STEPS 1024.0f     /* the sound driver's units in a volume of 1.0 */
#define AMB_DEFAULT_LM_MIN 300.0f    /* a new sound's range */
#define AMB_DEFAULT_LM_MAX 3000.0f

struct AMBBASE {
    DLE dle;                            /* InitAmbBase clears both words; ActivateAmb appends the emitter to the active list (ibDle 0) */
    u8 unknown_0x8[4];
    /* 0xC: the vtable pointer */
    virtual void AddRef();              /*  1: StartAmb, ActivateAmb call it */
    virtual void Release();             /*  2: OnAmbVoiceStarted, OnAmbVoicePolled call it */
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual int Slot8();                /*  8: StartSwAmbSfx compares its result with 2 */
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15(int arg1);      /* 15: UpdateAmbPositional calls it with 0 when the audible volume leaves 0 and 1 when it falls to 0 */
    virtual void Slot16();              /* 16: UpdateAmb calls it when grf bit 0x200 is set (guess at the name) */
};

struct AMB : AMBBASE {
    /* 0x10 */ f32 volume;              /* InitAmbBase sets 1.0; SetAmbVolume, UpdateAmb */
    /* 0x14 */ s32 pan;                 /* SetAmbPan (0 to 359 degrees); StartAmb */
    /* 0x18 */ f32 pitch;               /* StartAmb (x 1524); SetAmbPitch */
    /* 0x1C */ struct LO *palo;            /* UpdateAmbPositional tests its grfo bit 60; SetAmbPos, SetEmitterUnpositioned */
    /* 0x20 */ QW pos;                  /* UpdateAmbPositional converts it to world space; SetAmbPos */
    /* 0x30 */ f32 lmMin;               /* InitAmbBase sets 300.0; SetAmbRange; UpdateAmbPositional passes &lmMin to CalculateVolPan */
    /* 0x34 */ f32 lmMax;               /* InitAmbBase sets 3000.0; SetAmbRange */
    /* 0x38 */ DLE dleSnd;             /* SNDSYSTEM::dl (ibDle 0x38) links the emitters through it; UpdateSnd steps it */
    /* 0x40 */ s32 voice;               /* OnAmbVoiceStarted sets it; ContinueAmbVoice, PauseAmbVoice, StopSound pass it to the sound driver */
    /* 0x44 */ f32 volAudible;          /* InitAmbBase sets 1.0; StartAmb (x 1024); UpdateAmbPositional */
    /* 0x48 */ f32 fadeSeconds;         /* StopSound: above 0 the stop fades out over it (x 240); StopAmb sets it */
    /* 0x4C */ u16 cRef;               /* AMB_AddRef (slot 1) increments it, AMB_Release (slot 2) decrements it and destroys the emitter at 0; StreamAmb_AddRef/StreamAmb_Release do the same on the stream class's slots */
    /* 0x4E */ s16 cPause;              /* PauseAmb */
    /* 0x50 */ u16 grf;                 /* SetAmbGrf; StartAmb, UpdateAmb */
    /* 0x52 */ u16 fPending;            /* OnAmbVoiceStarted clears it; StartAmb sets it, UpdateAmb (retail loads it with lhu: unsigned) */
    u8 unknown_0x54[0xC];
    /* 0x60 */ union {
        s32 sfxid;                   /* InitAmb sets it; StartAmb */
        void *pstreamRecord;         /* a stream emitter holds the SNDENT record of its stream here (UpdateSnd, StopStream, InitStreamAmb) */
    };
    u8 unknown_0x64[4];
    /* 0x68 */ u64 played;              /* func_001FC878 adds the elapsed clock ticks while the emitter is unpaused and its start flag is clear */
};

#if defined(__mips__)
typedef char check_AMB_size[(sizeof(AMB) == 0x70) ? 1 : -1];
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void DeactivateAmb(AMB *pamb);
AMB *InitAmbBase(AMB *pamb);
}
#endif

#endif
