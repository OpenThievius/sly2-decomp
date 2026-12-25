// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sw.h"
#include "cfilelocation.h"
#include "cref.h"
#include "clock.h"
#include "cm.h"
#include "po.h"
#include "jt.h"
#include "blot.h"
#include "spawn.h"
#include "stackframe.h"

struct ACT;
struct BOOTQ;
struct SCREENWIPE;
#ifdef __mips__
struct STREAM { u8 unknown_0x0[0x70]; };
#else
#include "bislayout.h" /* host: the stream is the real class (vptr first, pointer-wide fields), never a flat retail-size view */
typedef BufferedFileStream STREAM;
#endif
extern "C" {
void DrainRenderFrames(int);
void SetFrameBufferMode(int);
void LeaveFrameBufferMode(int);
void *BufferedStream_ConstructFromBuffer(STREAM *, int, void *, int);
int BufferedFileStream_FOpenLocation(STREAM *, CFileLocation *);
void BufferedFileStream_Destructor(STREAM *, int);
void BufferedFileStream_Pump(STREAM *);
void BufferedFileStream_Close(STREAM *);
void EnableBufferedStreamUnpacking(STREAM *, int, int);
void ShutdownSwForLoad(SW *);
void InitClock(CLOCK *);
void SetPadSelectFlags(int);
void *memset(void *, int, unsigned int);
void *Sw_Construct(void *);
int FPlayQueuedMovies(void *);
void InitCm(CM *);
void AllocSwBuffers(SW *);
void LoadSwFromBrx(SW *, STREAM *);
void func_0020E740(SW *);
void ShowCountdownBlot(SW *, float);
void func_0014C258();
SPAWN *PloFindSpawn(SW *, int, int);
void ActivateSpawn(SPAWN *);
PO *PpoSwFocusBase(SW *);
PO *PpoSwFocus(SW *);
CRef func_001D8A38(const char *, ...);
void *PloFindSwObject_thunk(void *, int, int, void *);
int FIsBasicDerivedFrom(void *, int);
int GetPoVjoyMode(PO *);
int IEpisodeCurrent();
void SetBlotState(BLOT *, int);
void UpdateCmLast(CM *);
void SetResetFlag__FP2CM(CM *);
void bevy_camera_follow_activity(ACT *, int, void *);
void PostLoadWipe(SCREENWIPE *);
void RunNextBootQueueEntry(BOOTQ *);
extern CLOCK g_2dded0;
extern SW B_003DD490;
extern CM B_002DDF40;
extern ACT B_002DEB30;
extern char B_002F7980[];
extern char B_002F66B0[];
extern SCREENWIPE B_00443740;
extern BOOTQ B_002E1E88;
extern PO *g_2e1e40;
extern PO *g_2dd5bc;
extern PO *g_2f7900;
extern const char RO_002A8A88[];
}

// steer-ok: GMax keeps the time left as the first operand of the max (matching.md "Register allocation"); the helper of SetStepGravityRatio
#ifdef __mips__
static inline float GMax(float a, float b) { return a >? b; }
#else
static inline float GMax(float a, float b) { return a > b ? a : b; } /* host: GCC 2.95 has no >? on clang */
#endif

static inline int SameLevel(const LEVELID *left, const LEVELID *right)
{
    if (left == right) return 1;
    if (left == 0) return 0;
    if (right == 0) return 0;
    return (left->field_0x8 ^ left->field_0x38) == (right->field_0x8 ^ right->field_0x38);
}

/* a level with no file of its own */
static inline int FNoFile(const LEVELID *plevel) { return plevel->field_0x4 == plevel->field_0x3C; }

/* a location with its constructor */
struct FILELOCATION : CFileLocation { FILELOCATION() { kind = 2; Clear(); } };

/* points a location at a file on the disc by its hash and slot: 0 when the slot is empty */
static inline int SetLocation(CFileLocation *ploc, int hash, int slot)
{
    ploc->kind = 2;
    ploc->slot = slot;
    ploc->hash = hash;
    return slot != 0;
}

void ExecuteSwLoadRequest(SW *psw)
{
    if (psw->fLoadPending == 0)
        return;
    DrainRenderFrames(1);
    LOADREQ loadreq = psw->loadreq;
    psw->fLoadPending = 0;
    float tCountdown;
    if (loadreq.grf & 0xCD) {
        tCountdown = 0.0f;
    } else {
        tCountdown = GMax(psw->tEmit - g_2dded0.t, 0.0f);
    }
    char frame[0x10];
    CStackFrame_Construct(frame);
    SetFrameBufferMode(2);
    FILELOCATION location;
    int fFile = !FNoFile(&loadreq.level);
    if (fFile && !SetLocation(&location, (loadreq.level.field_0x0 ^ loadreq.level.field_0x34) + 0xCA0,
                                 loadreq.level.field_0x4 ^ loadreq.level.field_0x3C)) {
        CStackFrame_Destructor(frame, 2);
        return;
    }
    LEVELID *plevelCur = &psw->level;
    LEVELID *plevelNew = &loadreq.level;
    int fNewLevel = !SameLevel(plevelNew, plevelCur);
    STREAM stream;
    BufferedStream_ConstructFromBuffer(&stream, 0xD8000, B_002F7980, 0);
    if (fFile && !BufferedFileStream_FOpenLocation(&stream, &location)) {
        BufferedFileStream_Destructor(&stream, 2);
        CStackFrame_Destructor(frame, 2);
        return;
    }
    EnableBufferedStreamUnpacking(&stream, 0x4000, 0x70000000);
    BufferedFileStream_Pump(&stream);
    ShutdownSwForLoad(psw);
    InitClock(&g_2dded0);
    SetPadSelectFlags(8);
    memset(&B_003DD490, 0, sizeof(SW));
    memset(&B_003DD490, 0, sizeof(SW));
    Sw_Construct(&B_003DD490);
    if (FPlayQueuedMovies(B_002F66B0))
        fNewLevel = 1;
    InitCm(&B_002DDF40);
    psw->level = loadreq.level;
    psw->loadreq = loadreq;
    AllocSwBuffers(psw);
    if (fFile) {
        LoadSwFromBrx(psw, &stream);
        BufferedFileStream_Close(&stream);
    }
    func_0020E740(psw);
    if (tCountdown > 0.0f)
        ShowCountdownBlot(psw, tCountdown);
    if (fNewLevel || (psw->loadreq.grf & 0x40))
        func_0014C258();
    SPAWN *pspawn = PloFindSpawn(psw, psw->loadreq.field_0x44, psw->loadreq.field_0x48);
    if (pspawn) {
        ActivateSpawn(pspawn);
        psw->field_0x3C88 = psw->loadreq.field_0x44;
        psw->field_0x3C8C = psw->loadreq.field_0x48;
    }
    if (!PpoSwFocusBase(psw) && !PpoSwFocus(psw) && psw->clo > 0) {
        PO *ppo = 0;
        int oid = func_001D8A38(RO_002A8A88, 0).m_tag.m_n;
        if (oid != -1)
            ppo = (PO *)PloFindSwObject_thunk(psw, 5, oid, 0);
        if (!ppo) ppo = g_2e1e40;
        if (!ppo) ppo = g_2dd5bc;
        if (!ppo) ppo = g_2f7900;
        if (ppo) {
            ppo->Add();
            ppo->SetPlayable(1);
            if (pspawn) {
                int ilink;
                for (ilink = 0; ilink < pspawn->clink; ilink++) {
                    if (pspawn->alink[ilink].oidObject == ppo->oid)
                        break;
                }
                if (ilink >= pspawn->clink)
                    ppo->SetPosMatFromLo(pspawn);
            }
            for (int ilo = 0; ilo < psw->clo; ilo++) {
                LO *plo = psw->aplo[ilo];
                if (plo != ppo && FIsBasicDerivedFrom(plo, 0x34) && !GetPoVjoyMode((PO *)plo))
                    plo->Remove();
            }
        }
    }
    if (IEpisodeCurrent() == 0) {
        PO *ppoFocus = PpoSwFocusBase(psw);
        if (ppoFocus && FIsBasicDerivedFrom(ppoFocus, 0x34)) {
            BLOT *pblot = ((JT *)ppoFocus)->pblotBinocA;
            if (pblot && pblot->blots == 0)
                SetBlotState(pblot, 1);
        }
    }
    UpdateCmLast(&B_002DDF40);
    SetResetFlag__FP2CM(&B_002DDF40);
    bevy_camera_follow_activity(&B_002DEB30, 5, 0);
    LeaveFrameBufferMode(2);
    PostLoadWipe(&B_00443740);
    if (!fFile)
        RunNextBootQueueEntry(&B_002E1E88);
    BufferedFileStream_Destructor(&stream, 2);
    CStackFrame_Destructor(frame, 2);
}
