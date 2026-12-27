// SPDX-License-Identifier: GPL-3.0-or-later
// Retail 0X1ED7A8-0X1EE978: one source file, its end from the constructor list (config/us/whole_files.tsv).
// SAA, the screen animations (loading, cloning, updating) and their kinds: loop, pingpong, action segment, shuffle, eyes,
// scroller and circler.
#include "clock.h"
#include "splicesizes.h"
#include "sly2.h"
#include "types.h"
#include "m2c_macros.h"
#include "classinfo.h"
#include "lo.h"
#include "lm.h"
#include "sl.h"
#include "saa.h"
#include "shd.h"
#include "sdk_api.h"
#include "util_api.h"
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif

/* one in the 12-bit fixed point of SAA::du and dv, and its inverse */
#define UV_FIXED_ONE 4096.0f
#define UV_FIXED_STEP (1.0f / UV_FIXED_ONE)
#define TWO_PI 6.2831855f
#define ONE_OVER_TWO_PI 0.15915494f

struct BufferedStream;

extern CLASSINFO D_002BAAE8[];

unsigned short ReadBufferedU16(BufferedStream *);

extern "C" void ReadBufferedStreamBytes(BufferedStream *, int, void *);

/* loads the node of the class the stream names, and its record */
SAA *func_001ED7A8(SAA *owner, BufferedStream *stream)
{
    int cid = (int)ReadBufferedU16(stream);
    if (cid == -1) return 0;
    SAA *saa = (SAA *)D_002BAAE8[cid].pfnCreate();
    saa->owner = owner;
    char record[0x20];
    ReadBufferedStreamBytes(stream, 0x20, record);
    saa->LoadFromRecord(record);
    return saa;
}

extern "C" {
void AppendSlEntry(s32 *, void *);

void ClearSl(void *);

void ClearSle(void *);

void CopyAb__FPvT0Ui_1ED850(void *, void *, s32);

#ifdef __mips__
extern s32 B_003E159C;
#else
#define B_003E159C (*(s32 *)&B_003DD490.slSaa)
#endif

/* clones a node: a byte copy, with an unpack list and a place in the world's list of its own */
void *func_001ED850(BASIC *pobj) {
    struct CLASSINFO *pclassinfo = pobj->Slot6();
    SAA *pclone = (SAA *)pclassinfo->pfnCreate();
    CopyAb__FPvT0Ui_1ED850(pclone, pobj, pclassinfo->cb);
    ClearSl(&pclone->sl);
    ClearSle(&pclone->next);
    AppendSlEntry(&B_003E159C, pclone);
    return pclone;
}
}

/* the 0x20-byte record InitSaa and the subclasses' Init functions read (func_001ED7A8 reads it from the stream): each subclass
   reads the four floats at 0xC to 0x18 as its own parameters */
struct SAAF {
    s32 field_0x0;
    s32 field_0x4;
    u16 field_0x8;
    u16 field_0xA;
    union {
        struct { f32 field_0xC; f32 field_0x10; };
        LM loop;
    };
    union {
        struct { f32 field_0x14; f32 field_0x18; };
        LM pause;
    };
    union {
        s32 field_0x1C;
        u16 frame;
    };
};

extern "C" void AppendSlEntry_1ED8E0(s32 *, SAA *);

extern "C" void InitSl(SL *, s32);

extern "C" void PrependSlEntry(s32 *, SAA *);

#ifdef __mips__
extern "C" s32 B_003E159C;
#else
#endif

extern "C" void InitSaa(SAA *saa, SAAF *saaf) {
    saa->oid = saaf->field_0x0;
    saa->field_0x18 = saaf->field_0x4;
    saa->field_0x20 = saaf->field_0x8;
    saa->cframe = saaf->field_0xA;
    InitSl(&saa->sl, 0x10);
    if (saa->owner == 0) {
        PrependSlEntry(&B_003E159C, saa);
    } else {
        AppendSlEntry_1ED8E0(&B_003E159C, saa);
    }
}

/* one copy of a node's texture offset into a DMA packet, done again when the offset changes (func_001EC718: cb bytes from
   psrc to pdst) */
struct SAAUNPACK { int cb; void *psrc; int pdst; SAA *owner; SAAUNPACK *next; };

extern "C" int B_003DA790;

extern "C" SAAUNPACK B_003DA798[];

extern "C" void ClearSle_1ED960(void *);

extern "C" void PrependSlEntry_1ED960(void *, void *);

extern "C" void UnpackHelper__4VIFS3UPKiiPiPPUi_1ED960(void *, int, int, int, void *, void *);

extern "C" void func_001EC718(void *);

/* adds the node's texture offset to the VIF packet being built, and records where it went; only the first 0x200 are kept */
extern "C" int func_001ED960(SAA *saa, int address, void *vifs)
{
    SAAUNPACK unpackLocal;
    SAAUNPACK *unpack;
    if (B_003DA790 < 0x200) {
        unpack = &B_003DA798[B_003DA790++];
        ClearSle_1ED960(&unpack->next);
        PrependSlEntry_1ED960(&saa->sl, unpack);
        unpack->owner = saa;
    } else {
        unpack = &unpackLocal;
    }
    UnpackHelper__4VIFS3UPKiiPiPPUi_1ED960(vifs, 0xD, 1, address, unpack, &unpack->pdst);
    unpack->psrc = &saa->du;
    func_001EC718(unpack);
    return 1;
}

extern "C" {

s32 FUpdatableSaa__FP3SAA(struct SAA *saa) {
    if (saa->tLast != g_2dded0.t) {
        saa->tLast = g_2dded0.t;
        return 1;
    }
    return 0;
}
}

extern "C" {
void func_001EDA50(void) {

}
}

extern "C" {
f32 UCompleteSaa__FP3SAA(void) {
    return 0.0f;
}
}

extern "C" int FIsSlEmpty(void *);

extern "C" void SetSaiIframe(SAA *sai, int iframe)
{
    if (FIsSlEmpty(&sai->sl) != 0)
        return;
    int iframeLast = sai->cframe - 1;
    int iframeClamped;
    if (iframe < 0)
        iframeClamped = 0;
    else if (iframe > iframeLast)
        iframeClamped = iframeLast;
    else
        iframeClamped = iframe;
    unsigned short iframeNew = iframeClamped;
    if (sai->iframe != iframeNew) {
        sai->iframe = iframeNew;
        sai->fDirty = 1;
    }
}

/* the texture offset is kept as two 12-bit fractions */
void SetSaiDuDv(SAA *sai, float du, float dv)
{
    if (FIsSlEmpty(&sai->sl)) return;
    int duFixed = (int)(du * UV_FIXED_ONE + 0.5f) & 0xFFF;
    int dvFixed = (int)(dv * UV_FIXED_ONE + 0.5f) & 0xFFF;
    if (sai->du != duFixed || sai->dv != dvFixed) {
        sai->fDirty = 1;
        sai->dv = dvFixed;
        sai->du = duFixed;
    }
}

extern "C" {
s32 FMatchesSaaOid(struct SAA *saa, s32 *oid) {
    return *oid == saa->oid;
}
}

struct LOOP : SAA {
    /* 0x50 */ LM loop;            /* the range of seconds one pass takes */
    /* 0x58 */ LM pause;           /* the range of seconds it waits between passes */
    /* 0x60 */ float rate;         /* frames per second */
    /* 0x64 */ float gframe;
    /* 0x68 */ float req;          /* the pause drawn for this pass */
    /* 0x6C */ float cur;          /* the pause left */
};

extern "C" void InitSaa_1EDB98(SAA *, SAAF *);

extern "C" float GRandInRange(float, float);

extern "C" void InitLoop__FP4LOOPP4SAAF(LOOP *loop, SAAF *saaf)
{
    InitSaa_1EDB98(loop, saaf);
    LM *plmLoop = &loop->loop;
    LM *plmPause = &loop->pause;
    LM *plmLoopRecord = &saaf->loop;
    LM *plmPauseRecord = &saaf->pause;
    float dtLoopMin = plmLoopRecord->gMin, dtLoopMax = plmLoopRecord->gMax;
    plmLoop->gMin = dtLoopMin;
    plmLoop->gMax = dtLoopMax;
    float dtPauseMin = plmPauseRecord->gMin, dtPauseMax = plmPauseRecord->gMax;
    plmPause->gMin = dtPauseMin;
    plmPause->gMax = dtPauseMax;
    int frame = saaf->frame;
    float dtMin = plmLoop->gMin;
    loop->gframe = (float)frame;
    float dtLoop = GRandInRange(dtMin, plmLoop->gMax);
    loop->rate = (float)loop->cframe / dtLoop;
    float dtPause = GRandInRange(plmPause->gMin, plmPause->gMax);
    loop->req = dtPause;
    loop->cur = dtPause;
}

float GModPositive(float, float);

extern "C" void SetSaiIframe_1EDC40(SAA *, int);

void UpdateLoop(LOOP *ploop, float dt)
{
    if (FIsSlEmpty(&ploop->sl))
        return;
    int cframe = ploop->cframe;
    if (cframe < 2)
        return;
    float dtPause = ploop->cur;
    if (dtPause > 0.0f) {
        ploop->cur = dtPause - g_2dded0.dt;
        return;
    }
    float gframe = ploop->gframe + ploop->rate * g_2dded0.dt;
    ploop->gframe = gframe;
    if ((float)cframe <= gframe) {
        float dtLoop = GRandInRange(ploop->loop.gMin, ploop->loop.gMax);
        ploop->rate = (float)ploop->cframe / dtLoop;
        float dtPauseNew = GRandInRange(ploop->pause.gMin, ploop->pause.gMax);
        ploop->req = dtPauseNew;
        ploop->cur = dtPauseNew;
    }
    float gframeWrapped = GModPositive(ploop->gframe, (float)ploop->cframe);
    ploop->gframe = gframeWrapped;
    SetSaiIframe_1EDC40(ploop, (int)gframeWrapped);
}

extern "C" f32 UCompleteLoop__FP4LOOP(LOOP *loop) {
    return (loop->gframe / loop->rate) / (((f32)loop->cframe / loop->rate) + loop->req);
}

struct PINGPONG : SAA {
    /* 0x50 */ LM dt;              /* the range of seconds one sweep takes */
    /* 0x58 */ LM pause;           /* the range of seconds it waits at the start */
    /* 0x60 */ float sv;           /* frames per second, negative on the way back (UCompletePingpong) */
    /* 0x64 */ float gframe;
    /* 0x68 */ float dtReq;        /* the pause drawn for this sweep */
    /* 0x6C */ float dtPause;      /* the pause left */
};

extern "C" void InitSaa_1EDD60(SAA *, SAAF *);

extern "C" void InitPingpong__FP8PINGPONGP4SAAF(PINGPONG *pp, SAAF *saaf)
{
    InitSaa_1EDD60(pp, saaf);
    LM *plmSweep = &pp->dt;
    LM *plmPause = &pp->pause;
    float dtSweepMin = saaf->field_0xC;
    float dtSweepMax = saaf->field_0x10;
    plmSweep->gMin = dtSweepMin;
    plmSweep->gMax = dtSweepMax;
    float dtPauseMin = saaf->field_0x14;
    float dtPauseMax = saaf->field_0x18;
    plmPause->gMin = dtPauseMin;
    plmPause->gMax = dtPauseMax;
    int frame = saaf->frame;
    pp->gframe = (float)frame;
    float dtSweep = GRandInRange(plmSweep->gMin, plmSweep->gMax);
    int cframeBoth = pp->cframe << 1;
    pp->sv = (float)cframeBoth / dtSweep;
    float dtPause = GRandInRange(plmPause->gMin, plmPause->gMax);
    pp->dtReq = dtPause;
    pp->dtPause = dtPause;
}

extern "C" void SetSaiIframe_1EDE10(SAA *, int);

void UpdatePingpong(PINGPONG *ppingpong, float dt)
{
    if (FIsSlEmpty(&ppingpong->sl))
        return;
    int cframe = ppingpong->cframe;
    if (cframe < 2)
        return;
    if (ppingpong->dtPause > 0.0f) {
        ppingpong->dtPause -= g_2dded0.dt;
        return;
    }
    float sv = ppingpong->sv;
    float dgframe = sv * g_2dded0.dt;
    float gframe = ppingpong->gframe + dgframe;
    ppingpong->gframe = gframe;
    if ((float)cframe <= gframe) {
        ppingpong->gframe = gframe - dgframe;
        ppingpong->sv = -sv;
    }
    if (ppingpong->gframe < 0.0f) {
        ppingpong->gframe = 0.0f;
        float dtPingpong = GRandInRange(ppingpong->dt.gMin, ppingpong->dt.gMax);
        ppingpong->sv = (float)(ppingpong->cframe << 1) / dtPingpong;
        float dtPause = GRandInRange(ppingpong->pause.gMin, ppingpong->pause.gMax);
        ppingpong->dtReq = dtPause;
        ppingpong->dtPause = dtPause;
    }
    SetSaiIframe_1EDE10(ppingpong, (int)ppingpong->gframe);
}

extern "C" float UCompletePingpong__FP8PINGPONG(PINGPONG *pingpong)
{
    float speed = pingpong->sv;
    float distance;
    if (speed < 0.0f) {
        speed = -speed;
        distance = (float)(pingpong->cframe * 2) - pingpong->gframe;
    } else {
        distance = pingpong->gframe;
    }
    return (distance / speed) / ((float)(pingpong->cframe * 2) / speed + pingpong->dtReq);
}

struct ACTSEG : SAA {
    f32 field_0x50;
    f32 field_0x54;
};

extern "C" void InitSaa_1EDFA0(SAA *, SAAF *);

extern "C" void CloneActseg__FP6ACTSEGT0(ACTSEG *actseg, SAAF *saaf) {
    InitSaa_1EDFA0(actseg, saaf);
    f32 value50 = saaf->field_0xC;
    f32 value54 = saaf->field_0x10;
    actseg->field_0x54 = value54;
    actseg->field_0x50 = value50;
}

struct SHUFFLE : SAA {
    /* 0x50 */ float dtMin;
    /* 0x54 */ float dtMax;
    /* 0x58 */ float dtPause;
};

extern "C" void SetSaiIframe_1EDFE0(SAA *, int);

void UpdateShuffle(SHUFFLE *pshuffle, float dt)
{
    if (FIsSlEmpty(&pshuffle->sl))
        return;
    int cframe = pshuffle->cframe;
    if (cframe < 2)
        return;
    float dtPause;
    if (pshuffle->dtPause > 0.0f) {
        dtPause = pshuffle->dtPause - g_2dded0.dt;
    } else {
        int step = NRandInRange(1, cframe - 1);
        SetSaiIframe_1EDFE0(pshuffle, (pshuffle->iframe + step) % pshuffle->cframe);
        dtPause = GRandInRange(pshuffle->dtMin, pshuffle->dtMax);
    }
    pshuffle->dtPause = dtPause;
}

/* the state of a pair of blinking eyes */
enum EYESS {
    EYESS_NIL = -1,
    EYESS_OPEN = 0,    /* waiting for the next blink */
    EYESS_CLOSING = 1,
    EYESS_CLOSED = 2,  /* on the last frame */
    EYESS_OPENING = 3
};

struct EYES : SAA {
    /* 0x50 */ f32 dtBlink;        /* the time one blink takes */
    /* 0x54 */ f32 dtWaitMin;      /* the range of the wait between blinks */
    /* 0x58 */ f32 dtWaitMax;
    /* 0x5C */ f32 uNoWait;        /* the chance of blinking again at once */
    /* 0x60 */ s32 oidShd;         /* PsaiFromEyesShd compares a SHD's id with it */
    /* 0x64 */ s32 eyess;          /* EYESS */
    /* 0x68 */ f32 tEyess;         /* the clock time of the last change of state */
    /* 0x6C */ f32 dtWait;
    /* 0x70 */ f32 svframe;        /* frames per second while blinking */
    /* 0x74 */ f32 gframe;
    /* 0x78 */ f32 uClosed;        /* how far closed they rest, 0 to 1 */
};

extern "C" void InitSaa_1EE090(SAA *, SAAF *);

extern "C" void SetEyesEyess__FP4EYES5EYESS_1EE090(EYES *, s32);

extern "C" void InitEyes__FP4EYESP4SAAF(EYES *eyes, SAAF *saaf) {
    InitSaa_1EE090(eyes, saaf);
    eyes->oidShd = saaf->field_0x1C;
    eyes->dtBlink = saaf->field_0xC;
    f32 dtWaitMin = saaf->field_0x10;
    f32 dtWaitMax = saaf->field_0x14;
    eyes->dtWaitMin = dtWaitMin;
    eyes->dtWaitMax = dtWaitMax;
    eyes->uNoWait = saaf->field_0x18;
    eyes->eyess = EYESS_NIL;
    SetEyesEyess__FP4EYES5EYESS_1EE090(eyes, EYESS_OPEN);
}

extern "C" float GRandInRange__Fff_1EE100(float, float);

extern float g_2dded0_1EE100;

void SetEyesEyess__FP4EYES5EYESS(EYES *eyes, int eyess)
{
    if (eyess == eyes->eyess) return;
    if (eyess == EYESS_CLOSING) goto store;
    if (eyess < EYESS_CLOSED) {
        if (eyess == EYESS_OPEN) goto open;
        eyes->eyess = eyess;
        goto stamp;
    }
    if (eyess == EYESS_CLOSED) goto closed;
    eyes->eyess = eyess;
    goto stamp;

open:
    {
        int cframe = eyes->cframe;
        float svframe = (float)(cframe << 1) * (1.0f - eyes->uClosed) / eyes->dtBlink;
        eyes->gframe = (float)(cframe - 1) * eyes->uClosed;
        eyes->svframe = svframe;
        if (GRandInRange__Fff_1EE100(0.0f, 1.0f) < eyes->uNoWait) {
            eyes->dtWait = 0.0f;
        } else {
            eyes->dtWait = GRandInRange__Fff_1EE100(eyes->dtWaitMin, eyes->dtWaitMax);
        }
    }
    goto store;

closed:
    {
        int iframeLast = eyes->cframe - 1;
        if ((int)eyes->gframe == iframeLast) {
            eyes->eyess = eyess;
            goto stamp;
        }
        eyes->gframe = (float)iframeLast;
    }

store:
    eyes->eyess = eyess;

stamp:
    eyes->tEyess = g_2dded0_1EE100;
}

extern "C" s32 FIsSlEmpty_1EE228(SL *);

extern "C" void SetEyesEyess__FP4EYES5EYESS_1EE228(EYES*, s32);

extern "C" void SetSaiIframe_1EE228(SAA*, s32);

extern "C" void UpdateEyes__FP4EYESf(EYES* eyes) {
    if (FIsSlEmpty_1EE228(&eyes->sl) == 0) {
        s32 cframe = eyes->cframe;
        if (cframe >= 2) {
            s32 eyess = eyes->eyess;
            switch (eyess) {
            case EYESS_OPEN:
                if (eyes->dtWait <= (g_2dded0.t - eyes->tEyess)) {
                    eyess = EYESS_CLOSING;
                }
                break;
            case EYESS_CLOSING: {
                f32 dgframe = eyes->svframe * g_2dded0.dt;
                f32 gframe = eyes->gframe + dgframe;
                eyes->gframe = gframe;
                if ((f32)cframe <= gframe) {
                    f32 gframeBack = gframe - dgframe;
                    eyes->gframe = gframeBack;
                    eyess = ((s32)gframeBack == cframe - 1) ? EYESS_CLOSED : EYESS_OPENING;
                }
                break;
            }
            case EYESS_CLOSED:
                if (eyes->uClosed < 1.0f) {
                    eyess = EYESS_OPENING;
                }
                break;
            case EYESS_OPENING: {
                f32 gframe = eyes->gframe - (eyes->svframe * g_2dded0.dt);
                eyes->gframe = gframe;
                if (gframe <= ((f32)cframe * eyes->uClosed)) {
                    eyess = EYESS_OPEN;
                }
                break;
            }
            }
            SetEyesEyess__FP4EYES5EYESS_1EE228(eyes, eyess);
            SetSaiIframe_1EE228(eyes, (s32)eyes->gframe);
        }
    }
}

extern "C" void SetEyesEyess__FP4EYES5EYESS_1EE3B0(EYES *, s32);

extern "C" s32 SetSaiIframe_1EE3B0(SAA *, s32);

extern "C" void SetEyesClosed__FP4EYESf(EYES *eyes, f32 closed) {
    eyes->uClosed = closed;
    if (closed >= 1.0f) {
        SetEyesEyess__FP4EYES5EYESS_1EE3B0(eyes, EYESS_CLOSED);
    } else {
        eyes->eyess = EYESS_NIL;
        SetEyesEyess__FP4EYES5EYESS_1EE3B0(eyes, EYESS_OPEN);
    }
    SetSaiIframe_1EE3B0(eyes, (s32)eyes->gframe);
}

extern "C" int FMatchesSaaOid_1EE420(SAA *, SHD *);

int PsaiFromEyesShd__FP4EYESP3SHD(EYES *eyes, SHD *shd)
{
    return FMatchesSaaOid_1EE420(eyes, shd) != 0 || shd->oid == eyes->oidShd;
}

struct SCROLLER : SAA {
    /* 0x50 */ f32 speedU;
    /* 0x54 */ f32 speedV;
    /* 0x58 */ f32 modU;           /* the offsets wrap at these */
    /* 0x5C */ f32 modV;
    /* 0x60 */ f32 masterU;
    /* 0x64 */ f32 masterV;
};

extern "C" void InitSaa_1EE480(SAA *, SAAF *);

extern "C" void InitScroller__FP8SCROLLERP4SAAF(SCROLLER *scroller, SAAF *saaf) {
    InitSaa_1EE480(scroller, saaf);
    scroller->speedU = saaf->field_0xC;
    scroller->speedV = saaf->field_0x10;
    scroller->modU = saaf->field_0x14;
    scroller->modV = saaf->field_0x18;
    scroller->masterV = 1.0f;
    scroller->masterU = 1.0f;
}

extern "C" void SetSaiDuDv_1EE4E0(SAA *, float, float);

void UpdateScroller__FP8SCROLLERf(SCROLLER *pscroller)
{
    if (!FIsSlEmpty(&pscroller->sl)) {
        float du = fmodf((float)pscroller->du * UV_FIXED_STEP + pscroller->speedU * pscroller->masterU * g_2dded0.dt, pscroller->modU);
        float dv = fmodf((float)pscroller->dv * UV_FIXED_STEP + pscroller->speedV * pscroller->masterV * g_2dded0.dt, pscroller->modV);
        SetSaiDuDv_1EE4E0(pscroller, du, dv);
    }
}

extern "C" float UCompleteScroller__FP8SCROLLER(SCROLLER *scroller)
{
    float uComplete = 0.0f;
    if (scroller->speedU != 0.0f) uComplete += ((float)scroller->du * UV_FIXED_STEP / scroller->modU) * 0.5f;
    else uComplete += 0.5f;
    if (scroller->speedV != 0.0f) uComplete += ((float)scroller->dv * UV_FIXED_STEP / scroller->modV) * 0.5f;
    else uComplete += 0.5f;
    return uComplete;
}

extern "C" void SetScrollerMasterSpeeds__FP8SCROLLERff(SCROLLER *scroller, f32 masterU, f32 masterV) {
    scroller->masterU = masterU;
    scroller->masterV = masterV;
}

extern "C" {
struct CIRCLER : SAA {
    /* 0x50 */ f32 sw;         /* radians per second */
    /* 0x54 */ f32 sRadius;
    /* 0x58 */ f32 du;         /* the centre */
    /* 0x5C */ f32 dv;
};

void InitSaa_1EE688(struct SAA *, struct SAAF *);

void InitCircler__FP7CIRCLERP4SAAF(struct CIRCLER *circler, struct SAAF *saaf) {
    InitSaa_1EE688(circler, saaf);
    circler->sw = saaf->field_0xC;
    circler->sRadius = saaf->field_0x10;
    circler->du = saaf->field_0x14;
    circler->dv = saaf->field_0x18;
}
}

extern float g_2dded0_1EE6D8;

extern "C" float RadNormalize__Ff_1EE6D8(float);

extern "C" void ComputeSinCos_1EE6D8(float, float *, float *);

extern "C" void SetSaiDuDv_1EE6D8(float, float, SAA *);

extern "C" void UpdateCircler__FP7CIRCLERf(CIRCLER *pcircler, float dt)
{
    if (FIsSlEmpty(&pcircler->sl) != 0)
        return;
    float rad = RadNormalize__Ff_1EE6D8(g_2dded0_1EE6D8 * pcircler->sw);
    float aoffset[2];
    ComputeSinCos_1EE6D8(rad, &aoffset[0], &aoffset[1]);
    float du = aoffset[0] * pcircler->sRadius + pcircler->du;
    float dv = aoffset[1] * pcircler->sRadius + pcircler->dv;
    aoffset[0] = du; aoffset[1] = dv;
    SetSaiDuDv_1EE6D8(du, dv, pcircler);
}

extern "C" float GModPositive__Fff_1EE768(float, float);

extern "C" float g_2dded0_1EE768;

extern "C" float UCompleteCircler__FP7CIRCLER(CIRCLER *circler)
{
    return GModPositive__Fff_1EE768(g_2dded0_1EE768 * circler->sw, TWO_PI) * ONE_OVER_TWO_PI;
}

extern "C" void func_001EC718_1EE7B0(SAAUNPACK *);

extern "C" SAA *B_003E159C_1EE7B0;

/* copies the changed texture offsets into the packets that draw them */
extern "C" void FlushSaaUnpacks(void) {
    VECTOR unused;
    SAA *saa = B_003E159C_1EE7B0;
    SAAUNPACK *unpack;
    for (; saa != 0; saa = saa->next) {
        if (saa->fDirty != 0) {
            unpack = (SAAUNPACK *)saa->sl.pvFirst;
            saa->fDirty = 0;
            for (; unpack != 0; unpack = unpack->next)
                func_001EC718_1EE7B0(unpack);
        }
    }
}

extern "C" {
s32 CreateSlotheapSwAlign(s32 *, s32, s32, s32);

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

void AddRefSharedSlotheaps(s32 initialize, s32 priority) {
    if ((priority == 0xFFFF) && (initialize != 0)) {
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
s32 AddRefSharedSlotheaps_1EE958(s32, s32);

void AddRefSharedSlotheaps_thunk(void) {
    AddRefSharedSlotheaps_1EE958(1, 0xFFFF);
}
}
