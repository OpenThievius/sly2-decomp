// SPDX-License-Identifier: GPL-3.0-or-later
// Emitters: their records and spawn meshes, the particles and effects they make, and explosions.
#include "stackframe.h"
#ifndef __mips__
#include <math.h> /* host: the game's compiler has fabsf built in */
#endif
#include "splicesizes.h"
#include "sly2.h"
#include "pmfarg.h"
#include "clock.h"
#include "lo.h"
#include "so.h"
#include "emitter.h"
#include "expl.h"
#include "alo.h"
#include "rip.h"
#include "blip.h"
#include "cm.h"
#include "ploarray.h"
#include "vectorquad.h"
#include "types.h"
#include "alloc.h"
#include "include_asm.h"
#include "vu0inline.h"
#include "vu0class.h"
#include "ps2inline.h"
#include "matrix3q.h"
#include "emitmesh.h"
#include "crv.h"
#include "lm.h"
#include "sw.h"
#include "amb.h"
#include "phys.h"
#include "po.h"
#include "water.h"
#include "xf.h"
#include "util_api.h"

#define NO_OID -1
#define RATE_FRAMES_PER_SECOND 60.0f /* what scales a rate given per frame, in both versions */
#define PI 3.1415927f
#define HALF_PI 1.5707964f
#define TWO_PI 6.2831855f
#define BLIPS_PER_CHUNK 0x2B

#define LO_FLAGS_IN_PLACE 1 /* grfSw holds the flags itself; else pgrfentry points at them */
#define LO_FLAG_UPDATED 2

#define MESSAGE_OBJECT_REMOVED 1 /* a group of effects or particles the object listens to is gone */
#define FIND_EVERYWHERE 5      /* PloFindSwObject: any object with the id */

#define CID_EMITTER 0x1D
#define CID_EXPL 0x1E

/* EMITB::emitpk: what the record makes */
enum { SPAWN_PARTICLES = 0, SPAWN_EFFECTS = 1 };

/* EMITTER::emitk: when an emitter makes them */
enum {
    EMIT_UNSET = -1,
    EMIT_STEADY = 0,      /* at a rate */
    EMIT_KEEP_COUNT = 1,  /* as many as it takes to keep a number alive */
    EMIT_BURST = 2,       /* a burst, then a pause */
    EMIT_BURST_RATE = 3   /* at a rate given per frame, with pauses */
};

/* EMITB::emitok: where they start */
enum { START_AT_POINT = 0, START_IN_BOX = 1, START_ON_CURVE = 2, START_ON_MESH = 3 };

/* EMITB::emitnk: the direction they start in */
enum {
    DIRECTION_FIXED = 0,
    DIRECTION_FROM_POINT = 1,  /* away from a point */
    DIRECTION_ALONG_CURVE = 2,
    DIRECTION_ACROSS_CURVE = 3,
    DIRECTION_OF_CAMERA = 4,   /* fixed in the camera's space */
    DIRECTION_OF_MESH = 5      /* the mesh's normal */
};

/* EMITB::emitvk: what they take of the motion of the object they start from */
enum { MOTION_OF_POINT = 1, MOTION_ROTATION_ONLY = 2, MOTION_NONE = 3 };

#define RIPKIND_IMPACT 7
#define RIPKIND_FALLING 1
#define BLIP_KIND_SPINNING 2
#define BLIP_MOTION_CURVE 2 /* each particle flies to an end of its own */

/* EXPLSO::grfexpl: which words of a spawn message are given */
enum {
    MESSAGE_OBJECT = 1,
    MESSAGE_DIRECTION = 2,
    MESSAGE_POINT = 4,
    MESSAGE_SCALE = 8,
    MESSAGE_EFFECT_SCALE = 0x10,
    MESSAGE_TARGET = 0x20,
    MESSAGE_FRAME = 0x40,
    MESSAGE_COUNT = 0x80
};

// A vector whose first float is a union's.
struct __attribute__((aligned(16))) CURVEDEFAULTS {
    union {
        f32 x;
        u32 xBits;
    };
    f32 y, z, w;
};
// Four plain floats, unlike VECTOR, whose coordinates share a union with their array.
struct __attribute__((aligned(16))) PLAINVECTOR {
    f32 x, y, z, w;
};
union ZEROORVECTOR {
    VECTOR v;
    QW q;
};
// What a new record starts with, EMITB from 0x10: no reference object, the zero vector and the x axis.
struct STARTDEFAULTS {
    QW kinds;
    s32 oidReference;
    ZEROORVECTOR pos;
    VECTOR direction;
};
// What a new record starts with, its EMITV: the speed range and damping, the fall, the curl's axis, 200 to a ring, one second of life
// and the curve of its rate or size.
struct MOTIONDEFAULTS {
    CURVEDEFAULTS speed;
    PLAINVECTOR acceleration;
    VECTOR axis;
    f32 curl;
    s32 perRing;
    f32 spread;
    f32 lifetime;
    QW tiltAndSkip;
    QW birth;
    CURVEDEFAULTS curve;
};

extern "C" STARTDEFAULTS g_2de5b0;
extern "C" MOTIONDEFAULTS B_002DE5F0;

extern "C" void InitSpawnRecord(EMITB *record)
{
    memset(record, 0, sizeof(EMITB));
    record->cref = 1;
    record->emitpk = -1;
    *(STARTDEFAULTS *)&record->emitok = g_2de5b0;
    record->emitv = *(EMITV *)&B_002DE5F0;
}

extern "C" void InitXfm(EMITTER *);
extern "C" void InitDl__FP2DLi(void *, int);
extern "C" void func_001A6CA8(EMITTER *, int);

void InitEmitter(EMITTER *emitter)
{
    InitXfm(emitter);
    emitter->cParticlesLeft = -1;
    emitter->emitk = EMIT_UNSET;
    emitter->oidTarget = NO_OID;
    emitter->lmRate.gMax = 10.0f;
    emitter->lmRate.gMin = 10.0f;
    emitter->tUnpause = -1.0f;
    InitDl__FP2DLi(&emitter->dlSrc, 0x128);
    func_001A6CA8(emitter, 0);
    unsigned flags = emitter->grfSw;
    if (((flags ^ LO_FLAGS_IN_PLACE) & LO_FLAGS_IN_PLACE) != 0) {
        emitter->pgrfentry->grf |= LO_FLAG_UPDATED;
    } else {
        emitter->grfSw = flags | LO_FLAG_UPDATED;
    }
}

struct BufferedStream;

extern "C" VECTOR g_2a2dc0;
extern "C" float ReadBufferedFloat(BufferedStream *);
extern "C" unsigned short ReadBufferedU16(BufferedStream *);
extern "C" void ReadBufferedVector3(BufferedStream *, QW *);
extern "C" void *PvAllocSwImpl__Fi(ALLOCREQ *);
extern "C" void *AllocateZeroedFrontMemory(ALLOCREQ *);

/* Stores the unit vector along `*source`, or `fallback` when it is too short to have a direction */
static inline void NormalizeOrFallback(QW *result, QW *source, QW fallback)
{
    QW vector = *source;
    QW unit = SqrtX(SquaredLength(vector));
    if (LaneX(unit) < 0.0001f)
        unit = fallback;
    else
        unit = ScaleByReciprocalX(vector, unit);
    *result = unit;
}

/* Reads a spawn mesh from the level file: its vertices, then its triangles with their areas. A vertex's normal is the sum of its triangles'
   normals, so that a larger triangle counts more. */
extern "C" void ReadSpawnMesh(EMITMESH *mesh, BufferedStream *stream)
{
    ALLOCREQ request;
    int index;
    mesh->vertexCount = ReadBufferedU16(stream);
    request.cb = mesh->vertexCount * sizeof(QW);
    request.cbAlign = 0x10;
    mesh->vertices = (QW *)PvAllocSwImpl__Fi(&request);
    request.cb = mesh->vertexCount * sizeof(QW);
    request.cbAlign = 0x10;
    mesh->normals = (QW *)AllocateZeroedFrontMemory(&request);
    for (index = 0; index < mesh->vertexCount; index++)
        ReadBufferedVector3(stream, &mesh->vertices[index]);
    mesh->faceCount = ReadBufferedU16(stream);
    request.cb = mesh->faceCount * sizeof(EMITFACE);
    request.cbAlign = 0x10;
    mesh->faces = (EMITFACE *)PvAllocSwImpl__Fi(&request);
    mesh->area = 0.0f;
    for (int faceIndex = 0; faceIndex < mesh->faceCount; faceIndex++) {
        EMITFACE *face = &mesh->faces[faceIndex];
        for (index = 0; index < 3; index++)
            face->vertex[index] = ReadBufferedU16(stream);
        face->area = ReadBufferedFloat(stream);
        mesh->area += face->area;
        QW origin = mesh->vertices[face->vertex[0]];
        QW normal = CrossProduct(VectorSub(mesh->vertices[face->vertex[1]], origin), VectorSub(mesh->vertices[face->vertex[2]], origin));
        for (index = 0; index < 3; index++) {
            QW *vertexNormal = &mesh->normals[face->vertex[index]];
            *vertexNormal = VectorAdd(*vertexNormal, normal);
        }
    }
    ReadBufferedVector3(stream, &mesh->center);
    for (index = 0; index < mesh->vertexCount; index++)
        NormalizeOrFallback(&mesh->normals[index], &mesh->normals[index], *(QW *)&g_2a2dc0);
}

extern "C" {
void func_001C4848(SW *, EMITTER *);

extern SW B_003DD490;

void AddSwFocusFollower_thunk(EMITTER *emitter) {
    func_001C4848(&B_003DD490, emitter);
}
}

/* a member function pointer as the read-only data holds it */
struct METHODWORDS { u64 words; } __attribute__((packed));

extern "C" const METHODWORDS D_002A5140; /* ReparentEffectSpawnerToSource */
extern "C" const float RO_002A5148; /* the largest float: never */
extern "C" char B_003DD490_159500[];
extern "C" void BindEmitter(EMITTER *);
extern "C" void QueueSwCallback(char *, EMITTER *, PMFARG, int);
extern "C" float GRandInRange(float, float);
extern "C" void PauseEmitterIndefinite__FP7EMITTER_159500(EMITTER *);
extern "C" void HoldEffectSpawnerFor_159500(EMITTER *, float);
extern "C" EMITTER *PloFindSwObject_thunk(char *, int, int, void *);
extern "C" EMITTER *PloNew(int, void *, int, int);
extern "C" void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *, void *);
extern "C" void func_001A6CA8_159500(EMITTER *, int);
extern "C" MATRIX3Q *PmatLoWorld(LO *);
extern "C" void AppendDlEntry(void *, EMITTER *);

/* Once the level is loaded: finds what the record names, chooses when to emit if the level did not say, starts the rate or the first pause, and
   scales the rate by the size of the box. An emitter with a target feeds that emitter, which is made as a copy of this one when it does not
   exist yet, and does nothing itself. */
extern "C" void StartEffectSpawner(EMITTER *emitter)
{
    BindEmitter(emitter);
    if (emitter->pemitb->pinfo->plo != 0)
        QueueSwCallback(B_003DD490_159500, emitter, PMF_ARG(D_002A5140, D_002A5140.words), 0);
    if (emitter->emitk == EMIT_UNSET) {
        if (emitter->uPause != 0.0f || emitter->fPauseIndefinite != 0)
            emitter->emitk = EMIT_BURST_RATE;
        else if (emitter->cMax != 0.0f)
            emitter->emitk = EMIT_KEEP_COUNT;
        else
            emitter->emitk = EMIT_STEADY;
    }
    switch (emitter->emitk) {
    case EMIT_BURST:
        emitter->tReset = RO_002A5148;
        emitter->rate = GRandInRange(emitter->lmRate.gMin, emitter->lmRate.gMax);
        if (emitter->fPauseIndefinite != 0)
            PauseEmitterIndefinite__FP7EMITTER_159500(emitter);
        else if (GRandInRange(0.0f, 1.0f) <= emitter->uPause)
            HoldEffectSpawnerFor_159500(emitter, GRandInRange(emitter->lmPause.gMin, emitter->lmPause.gMax));
        break;
    case EMIT_BURST_RATE:
        emitter->tReset = RO_002A5148;
        emitter->rate = GRandInRange(emitter->lmRate.gMin, emitter->lmRate.gMax) * RATE_FRAMES_PER_SECOND;
        if (emitter->fPauseIndefinite != 0)
            PauseEmitterIndefinite__FP7EMITTER_159500(emitter);
        else if (GRandInRange(0.0f, 1.0f) <= emitter->uPause)
            HoldEffectSpawnerFor_159500(emitter, GRandInRange(emitter->lmPause.gMin, emitter->lmPause.gMax));
        break;
    case EMIT_STEADY:
    case EMIT_KEEP_COUNT:
        emitter->tReset = 1.0f;
        emitter->dtReset = 1.0f;
        emitter->rate = GRandInRange(emitter->lmRate.gMin, emitter->lmRate.gMax);
        break;
    }
    EMITB *record = emitter->pemitb;
    emitter->svRate = 1.0f;
    if (record->emitok == START_IN_BOX) {
        EMITBBOX *box = record->pbox;
        if (record->pinfo->plo != 0) {
            float sizeX = fabsf(box->maxX - box->minX);
            float sizeY = fabsf(box->maxY - box->minY);
            float sizeZ = fabsf(box->maxZ - box->minZ);
            float longestSide;
            if (sizeY < sizeX && sizeZ < sizeX)
                longestSide = sizeX;
            else if (sizeZ < sizeY)
                longestSide = sizeY;
            else
                longestSide = sizeZ;
            emitter->sRadius = longestSide * 0.5f;
        }
        if (emitter->field_0x100 != 0) {
            if (emitter->cMax != 0.0f)
                emitter->svRate = (box->maxX - box->minX) * (box->maxY - box->minY) * (box->maxZ - box->minZ) * 0.000001f;
            else
                emitter->svRate = (box->maxY - box->minY) * (box->maxZ - box->minZ) * 0.0001f;
        }
    }
    if (emitter->oidTarget != NO_OID) {
        EMITTER *target = PloFindSwObject_thunk(B_003DD490_159500, FIND_EVERYWHERE, emitter->oidTarget, 0);
        if (target == 0) {
            target = PloNew(CID_EMITTER, 0, emitter->oidTarget, NO_OID);
            ALLOCREQ request;
            request.cb = sizeof(EMITB);
            request.cbAlign = 0x10;
            EMITB *targetRecord = (EMITB *)PvAllocSwCopyImpl__FiPv(&request, emitter->pemitb);
            target->pemitb = targetRecord;
            targetRecord->cref = 1;
            EMITBINFO *references = emitter->pemitb->pinfo;
            if (references->plo != 0) {
                request.cbAlign = 0x10;
                request.cb = sizeof(EMITBINFO);
                target->pemitb->pinfo = (EMITBINFO *)PvAllocSwCopyImpl__FiPv(&request, references);
                target->pemitb->oidReference = NO_OID;
                target->pemitb->pinfo->plo = 0;
            }
            target->emitk = emitter->emitk;
            target->cParticlesLeft = emitter->cParticlesLeft;
            target->bytesRate = emitter->bytesRate;
            target->field_0x100 = emitter->field_0x100;
            target->uPause = emitter->uPause;
            target->bytesPause = emitter->bytesPause;
            target->cMax = emitter->cMax;
            target->fPauseIndefinite = emitter->fPauseIndefinite;
            func_001A6CA8_159500(target, 1);
            target->Slot30(PmatLoWorld(emitter));
        }
        emitter->ensured = 0;
        AppendDlEntry(&target->dlSrc, emitter);
        int flags = emitter->grfSw;
        if (((flags ^ LO_FLAGS_IN_PLACE) & LO_FLAGS_IN_PLACE) != 0)
            emitter->pgrfentry->grf = (s32)emitter->pgrfentry->grf & ~LO_FLAG_UPDATED;
        else
            emitter->grfSw = flags & ~LO_FLAG_UPDATED;
    }
}

extern "C" {
void func_001A58D0(EMITTER *, LO *, s32);

LO *func_001A5BF0(LO *);

/* Makes the emitter a child of the object its record follows. */
void ReparentEffectSpawnerToSource(EMITTER *emitter) {
    func_001A58D0(emitter, func_001A5BF0(emitter->pemitb->pinfo->plo), 0);
}
}

extern "C" void UnsubscribeLoObject(void *, void *);

/* Forgets a group of effects or particles that ended. */
void ReleaseEndedSpawnerOwners(EMITTER *emitter, int message, void *sender) {
    if (message == MESSAGE_OBJECT_REMOVED) {
        if (sender == emitter->pripg) {
            UnsubscribeLoObject(sender, emitter);
            emitter->pripg = 0;
        } else if (sender == emitter->pblipg) {
            UnsubscribeLoObject(sender, emitter);
            emitter->pblipg = 0;
        }
    }
}

extern "C" {
EMITTER *MarkEffectSpawnerChanged(EMITTER *emitter, s32 value) {
    if (value == 1) {
        emitter->ensured = 1;
    }
    return emitter;
}
}

extern "C" QW PosLoWorld(void *);
extern "C" f32 GModPositive__Fff(f32, f32);

/* Keeps the particles of an emitter with a box around what it follows: one that left the box on one side comes back in on the other. */
extern "C" void WrapSpawnerParticlesIntoBox(EMITTER *emitter)
{
    VECTOR size;
    VECTOR boxMin;
    VECTOR boxMax;
    VECTOR *particle;
    if (emitter->sRadius > 0.0001f) {
        size.z = emitter->sRadius;
        size.y = emitter->sRadius;
        size.x = emitter->sRadius;
        LO *reference = emitter->pemitb->pinfo->plo;
        if (reference != 0) {
            QW pos = PosLoWorld(reference);
            *(QW *)&boxMin = VectorSub(pos, *(QW *)&size);
            *(QW *)&boxMax = VectorAdd(PosLoWorld(emitter->pemitb->pinfo->plo), *(QW *)&size);
        } else {
            VECTORQUAD minusOne;
            minusOne.q = VectorFromFloat(-1.0f);
            *(QW *)&boxMin = VectorScaleX(*(QW *)&size, minusOne.q);
            *(QW *)&boxMax = *(QW *)&size;
        }
        VECTOR shift;
        VECTOR vecUnused;  // never read or written: it holds a 16-byte slot of the frame
        f32 side = 2.0f * emitter->sRadius;
        size.z = side;
        size.y = side;
        size.x = side;
        if (emitter->pemitb->emitpk == SPAWN_PARTICLES) {
            if (emitter->pblipg != 0) {
                for (BLIP *chunk = (BLIP *)emitter->pblipg->dlBlips.head; chunk != 0; chunk = (BLIP *)chunk->dle.next) {
                    VECTOR *positions = chunk->buffers[chunk->iblipfLatest].pos;
                    for (s32 index = 0; index < chunk->cblipe; index++) {
                            particle = &positions[index];
                            if (particle->x < boxMin.x || boxMax.x < particle->x) {
                                shift.x = (boxMin.x + GModPositive__Fff(particle->x - boxMin.x, size.x)) - particle->x;
                                particle->x += shift.x;
                            }
                            if (particle->y < boxMin.y || boxMax.y < particle->y) {
                                shift.y = (boxMin.y + GModPositive__Fff(particle->y - boxMin.y, size.y)) - particle->y;
                                particle->y += shift.y;
                            }
                            if (particle->z < boxMin.z || boxMax.z < particle->z) {
                                shift.z = (boxMin.z + GModPositive__Fff(particle->z - boxMin.z, size.z)) - particle->z;
                                particle->z += shift.z;
                            }
                    }
                }
            }
        }
    }
}

extern "C" {
void OnEmitterValuesChanged__FP7EMITTER_159C80(EMITTER *);
void PauseEmitterIndefinite__FP7EMITTER(EMITTER *);
void HoldEffectSpawnerFor_159C80(EMITTER *, float);
int IsEffectSpawnerHeld_159C80(EMITTER *);
void WrapSpawnerParticlesIntoBox_159C80(EMITTER *);
void UpdateLo(void *);
QW PosLoWorld(void *);
int FIsLoInWorld(void *);
int FIsDlEmpty__FP2DL_159C80(void *);
int CPvDl__FP2DL(void *);
float GRandInRange(float, float);
extern CM B_002DDF40;
}

void EmitParticles(int cparticle, EMITB *pemitb, EMITG *pemitg);

/* Emits what is due. An emitter that feeds another one does nothing; one that is too far from the camera, or whose sources all are, waits. */
extern "C" void UpdateEffectSpawner(EMITTER *emitter, float dt)
{
    if (emitter->ensured)
        OnEmitterValuesChanged__FP7EMITTER_159C80(emitter);
    UpdateLo(emitter);
    if (emitter->oidTarget != NO_OID)
        return;
    if (!FIsDlEmpty__FP2DL_159C80(&emitter->dlSrc)) {
        for (EMITTER *source = (EMITTER *)emitter->dlSrc.head; source; source = (EMITTER *)source->dleSrc.next) {
            if (!FIsLoInWorld(source))
                continue;
            if (!source->psoParent)
                goto active;
            float radius = source->radius * B_002DDF40.rMrd;
            QW delta = VectorSub(PosLoWorld(source), B_002DDF40.mat.row[3]);
            int isNear = LaneX(SquaredLength(delta)) < radius * radius;
            if (isNear)
                goto active;
        }
        return;
    } else if (emitter->psoParent) {
        float radius = emitter->radius * B_002DDF40.rMrd;
        QW delta = VectorSub(PosLoWorld(emitter), B_002DDF40.mat.row[3]);
        int isFar = radius * radius < LaneX(SquaredLength(delta));
        if (isFar)
            return;
    }
active:
    if (IsEffectSpawnerHeld_159C80(emitter))
        return;
    int count = 0;
    switch (emitter->emitk) {
    case EMIT_BURST_RATE: {
        float exactCount = emitter->fracParticles + emitter->rate * emitter->svRate * g_2dded0.dt;
        count = (int)exactCount;
        emitter->fracParticles = exactCount - count;
        if (count > 1.0f) {
            int left = emitter->cParticlesLeft;
            if (left >= 0) {
                if (count >= left)
                    count = left;
                emitter->cParticlesLeft = left - count;
            }
            if (emitter->fPauseIndefinite) {
                PauseEmitterIndefinite__FP7EMITTER(emitter);
                emitter->rate = GRandInRange(emitter->lmRate.gMin, emitter->lmRate.gMax) * RATE_FRAMES_PER_SECOND;
            } else if (GRandInRange(0.0f, 1.0f) <= emitter->uPause) {
                HoldEffectSpawnerFor_159C80(emitter, GRandInRange(emitter->lmPause.gMin, emitter->lmPause.gMax));
                emitter->rate = GRandInRange(emitter->lmRate.gMin, emitter->lmRate.gMax) * RATE_FRAMES_PER_SECOND;
            }
        }
        break;
    }
    case EMIT_BURST: {
        int left = emitter->cParticlesLeft;
        count = (int)emitter->rate;
        if (left >= 0) {
            if (count >= left)
                count = left;
            emitter->cParticlesLeft = left - count;
        }
        if (emitter->fPauseIndefinite)
            PauseEmitterIndefinite__FP7EMITTER(emitter);
        else if (GRandInRange(0.0f, 1.0f) <= emitter->uPause)
            HoldEffectSpawnerFor_159C80(emitter, GRandInRange(emitter->lmPause.gMin, emitter->lmPause.gMax));
        emitter->rate = GRandInRange(emitter->lmRate.gMin, emitter->lmRate.gMax);
        break;
    }
    case EMIT_STEADY: {
        float exactCount = emitter->fracParticles + emitter->rate * emitter->svRate * g_2dded0.dt;
        count = (int)exactCount;
        emitter->fracParticles = exactCount - count;
        if (count) {
            int left = emitter->cParticlesLeft;
            if (left >= 0) {
                if (count >= left)
                    count = left;
                emitter->cParticlesLeft = left - count;
            }
        }
        break;
    }
    case EMIT_KEEP_COUNT: {
        int wanted = (int)(emitter->cMax * emitter->svRate);
        int existing;
        if (!emitter->pemitb->emitpk) {
            BLIPG *blipg = emitter->pblipg;
            existing = blipg ? blipg->cblipe : 0;
        } else {
            RIPG *ripg = emitter->pripg;
            existing = ripg ? CPvDl__FP2DL(&ripg->rips) : 0;
        }
        int missing = wanted - existing;
        count = 0;
        if (count < missing)
            count = missing;
        break;
    }
    }
    if (count) {
        VECTOR posEmit;  // never read or written: it holds a 16-byte slot of the frame
        EMITG groups;
        memset(&groups, 0, sizeof(groups));
        groups.plo = emitter;
        groups.ppblipg = &emitter->pblipg;
        groups.ppripg = &emitter->pripg;
        EMITBINFO *references = emitter->pemitb->pinfo;
        LO *savedReference = references->plo;
        if (!savedReference && !references->pobj)
            references->plo = emitter;
        EmitParticles(count, emitter->pemitb, &groups);
        emitter->pemitb->pinfo->plo = savedReference;
    }
    if (g_2dded0.t >= emitter->tReset) {
        emitter->rate = GRandInRange(emitter->lmRate.gMin, emitter->lmRate.gMax);
        emitter->tReset = g_2dded0.t + emitter->dtReset;
    }
    WrapSpawnerParticlesIntoBox_159C80(emitter);
}

extern "C" {

void HoldEffectSpawnerFor(EMITTER *emitter, f32 duration) {
    emitter->tUnpause = g_2dded0.t + duration;
}
}

extern const float RO_002A514C; /* the largest float: never */

void PauseEmitterIndefinite__FP7EMITTER(EMITTER *emitter) {
    emitter->tUnpause = RO_002A514C;
}

extern "C" {
void UnpauseEmitter__FP7EMITTER(EMITTER *emitter) {
    emitter->tUnpause = -1.0f;
}
}

extern "C" float g_2dded0_15A170;

/* Whether the emitter waits: it is paused, or it emits steadily and has nothing left to emit. */
extern "C" int IsEffectSpawnerHeld(EMITTER *emitter) {
    if (g_2dded0_15A170 < emitter->tUnpause) return 1;
    int mode = emitter->emitk;
    if (mode < EMIT_BURST) {
        if (mode >= EMIT_STEADY) {
            if (emitter->cParticlesLeft == 0) return 1;
        }
    }
    return 0;
}

extern "C" {
f32 GRandInRange_15A1C0(f32, f32);

void ApplySpawnRecordLook(BLIPG *, EMITB *);

void CopyEffectOwnerMargin(RIPG *, EMITB *);

/* Hands a changed record to the groups the emitter feeds, and draws a new rate. */
void OnEmitterValuesChanged__FP7EMITTER(EMITTER *emitter) {
    f32 rate;

    emitter->ensured = 0;
    BLIPG *blipg = emitter->pblipg;
    if (blipg != 0) {
        ApplySpawnRecordLook(blipg, emitter->pemitb);
    }
    RIPG *ripg = emitter->pripg;
    if (ripg != 0) {
        CopyEffectOwnerMargin(ripg, emitter->pemitb);
    }
    if (emitter->emitk == EMIT_BURST_RATE) {
        rate = GRandInRange_15A1C0(emitter->lmRate.gMin, emitter->lmRate.gMax) * RATE_FRAMES_PER_SECOND;
    } else {
        rate = GRandInRange_15A1C0(emitter->lmRate.gMin, emitter->lmRate.gMax);
    }
    emitter->rate = rate;
}
}

extern "C" void PauseEmitterIndefinite__FP7EMITTER_15A240();
extern "C" void UnpauseEmitter__FP7EMITTER_15A240(EMITTER *);

/* Sets how many the emitter may still make: 0 stops a steady emitter and -1 has it go on without a limit. */
extern "C" void SetEffectSpawnerLimit(EMITTER *emitter, s32 limit) {
    switch (emitter->emitk) {
    case EMIT_UNSET:
        emitter->cParticlesLeft = limit;
        break;
    case EMIT_STEADY:
        if (limit == 0) {
            PauseEmitterIndefinite__FP7EMITTER_15A240();
        } else if (limit == -1) {
            UnpauseEmitter__FP7EMITTER_15A240(emitter);
        } else {
            emitter->cParticlesLeft = limit;
        }
        break;
    }
    emitter->ensured = 1;
}

extern "C" {
void SetEffectSpawnerTriggered(EMITTER *emitter, s32 triggered) {
    emitter->fPauseIndefinite = triggered;
    emitter->ensured = 1;
}
}

extern "C" int D_002BDEB0[]; /* the wading sounds */
extern "C" SW B_003DD490;
extern "C" int FIsBasicDerivedFrom(LO *, int);
extern "C" void SetAmbVolume(AMB *, float);
extern "C" void StopAmb(AMB *, float);
extern "C" AMB *NewEmitter(int);
extern "C" void SetEmitterUnpositioned(AMB *, LO *);
extern "C" void SetAmbRange(AMB *, float, float);
extern "C" void VirtualRefPtr_Assign(AMB **, AMB *);
extern "C" RIP *CreateEffect(SW *, int, RIPG *);
extern "C" void SpawnEffectsAt(QW, QW, int, EMITRIP *, EMITV *, EMITBINFO *, RIPG **, LO *);

static inline float GClamp(float value, float low, float high)
{
    if (value < low)
        return low;
    if (high < value)
        return high;
    return value;
}

#define WADING_SPEED 10.0f
#define SPLASHING_SPEED 500.0f

/* What an object does to the surface of a water it stands in: a wading sound (playable objects), ripples at an interval that shortens
   with its speed against the current, and droplets above SPLASHING_SPEED */
extern "C" void SpawnSurfaceContactEffects(SO *object, WATER *water, float dt, QW current, QW posSurface, float shortestInterval, float scale)
{
    float speed = LaneX(SqrtX(SquaredLength(VectorSub(current, object->GetVelocityVec()))));
    float random = GRandInRange(0.0f, 3.0f);
    int makesRipple = random < dt;
    PO *playable = FIsBasicDerivedFrom(object, CID_PO) ? (PO *)object : 0;
    if (speed > WADING_SPEED || makesRipple) {
        float strength = GClamp((speed - WADING_SPEED) * 0.0012658228f, 0.0f, 1.0f);
        if (playable != 0 && water->fSound != 0) {
            AMB **sound = &playable->pamb;
            float volume = strength * 0.9f + 0.1f;
            if (*sound != 0) {
                SetAmbVolume(*sound, volume);
            } else {
                AMB *newSound = NewEmitter(D_002BDEB0[NRandInRange(0, 3)]);
                SetEmitterUnpositioned(newSound, playable);
                SetAmbRange(newSound, 100.0f, 1000.0f);
                SetAmbVolume(newSound, volume);
                VirtualRefPtr_Assign(sound, newSound);
            }
        }
        if (!makesRipple) {
            float interval = 1.0f - strength * (1.0f - shortestInterval);
            if (playable != 0) {
                makesRipple = interval < g_2dded0.t - playable->tRipple;
            } else {
                int ripplesNow = (int)(g_2dded0.t / interval);
                int ripplesNext = (int)((g_2dded0.t + dt) / interval);
                makesRipple = ripplesNow != ripplesNext;
            }
            if (!makesRipple)
                return;
        }
        if (water->ploRipple == 0)
            return;
        RIP *ripple = CreateEffect(&B_003DD490, RIPKIND_IMPACT, 0);
        if (ripple == 0)
            return;
        ripple->Slot1(posSurface, scale, 0);
        ripple->radius.c0 = scale;
        ripple->radius.c1 = scale * 0.6f;
        ripple->palo = (ALO *)water->ploRipple;
        if (playable != 0)
            playable->tRipple = g_2dded0.t;
        if (speed > SPLASHING_SPEED && water->ploDroplet != 0) {
            EMITRIP look = { RIPKIND_FALLING, 0, water->ploDroplet->oid, water->ploRipple->oid, water->oid, 0.0f, { { 8.0f, 12.0f } }, 1.0f };
            EMITV motion = { { { speed * 0.5f, speed * 0.75f } }, 0.0f, 1.0f, object->pphys->dvGravity, *(QW *)&g_2a2dc0, 0.0f, 0, 1.0f, 5.0f,
                { { 0.3926991f, 1.0471976f } }, { { 0.0f, 0.0f } }, { { 0.0f, 0.0f } }, { 0 }, { { 1.0f, 0.0f, -1.0f } } };
            EMITBINFO references;
            memset(&references, 0, sizeof(references));
            VECTOR pos;
            *(QW *)&pos = posSurface;
            pos.z += 30.0f;
            QW dropletPos = *(QW *)&pos;
            QW normal = *(QW *)&g_2a2dc0;
            references.palo = (ALO *)water->ploDroplet;
            references.field_0xC = (sptr)water->ploRipple;
            references.field_0x10 = (sptr)water;
            SpawnEffectsAt(dropletPos, normal, NRandInRange(4, 6), &look, &motion, &references, 0, 0);
        }
    } else if (playable != 0) {
        AMB **sound = &playable->pamb;
        if (sound && *sound) {
            StopAmb(*sound, 0.0f);
            VirtualRefPtr_Assign(sound, 0);
        }
    }
}

/* the part of an EMITB from emitok on, which says where its particles start and which way they face: a view with its own names, and the
   random offset along the normal, which EMITB has as unnamed bytes */
struct EMITSTART {
    /* 0x00 */ s32 shapeKind;
    /* 0x04 */ s32 directionKind;
    u8 unknown_0x8[0xC];
    /* 0x14 */ LM offset;           /* how far along its normal a particle starts */
    u8 unknown_0x1C[0x4];
    union {
        /* 0x20 */ QW pos;          /* START_AT_POINT */
        EMITBBOX *box;              /* START_IN_BOX */
        EMITMESH *mesh;             /* START_ON_MESH */
    };
    /* 0x30 */ QW direction;        /* the normal, or the centre it points away from */
};

extern "C" QW g_2a2da0;
extern "C" void GetPathPosFromS(CRV *, QW *, QW *, float);

/* *result = the unit vector of `vector`, or the fallback when it is shorter than 0.0001 */
static inline void NormalizeOrFallback(QW *result, QW vector, QW fallback)
{
    QW length = SqrtX(SquaredLength(vector));
    if (LaneXMoved(length) < 0.0001f)
        *result = fallback;
    else
        *result = ScaleByReciprocalX(vector, length);
}

static inline QW ScaleVector(QW vector, float scale)
{
    VectorHolder holder = VectorHolderFromFloat(scale);
    return VectorScaleX(vector, holder.m_q);
}

/* the point of a triangle with a weight for each corner */
static inline QW BlendTriangle(float weightA, QW cornerA, float weightB, QW cornerB, float weightC, QW cornerC)
{
    return BlendThreeX(VectorHolderFromFloat(weightA).m_q, cornerA, VectorHolderFromFloat(weightB).m_q, cornerB, VectorHolderFromFloat(weightC).m_q, cornerC);
}

static inline float GRandInLm(LM *range) { return GRandInRange(range->gMin, range->gMax); }

static inline QW RotateVector(QW vector, const MATRIX3Q *rotation)
{
    return TransformVector(vector, rotation->row[0], rotation->row[1], rotation->row[2]);
}

/* a vector of the camera's space in the world */
static inline QW RotateVectorByCamera(QW vector, const CM *camera)
{
    return RotateVector(vector, (const MATRIX3Q *)&camera->mat);
}

/* Chooses where particle `index` of `count` starts, and the direction it faces: a point of the emitter's kind (fixed, in a box, along a
   path, on a mesh) moved along the unit normal by a random distance */
extern "C" void ChooseSpawnPosition(EMITB *record, int index, int count, VECTOR *pos, VECTOR *normal)
{
    EMITSTART *start = (EMITSTART *)&record->emitok;
    switch (start->shapeKind) {
    case START_AT_POINT:
        *(QW *)pos = start->pos;
        break;
    case START_IN_BOX: {
        EMITBBOX *box = start->box;
        pos->x = GRandInRange(box->minX, box->maxX);
        pos->y = GRandInRange(box->minY, box->maxY);
        pos->z = GRandInRange(box->minZ, box->maxZ);
        break;
    }
    case START_ON_CURVE: {
        CRV *curve = (CRV *)record->pinfo->pobj;
        if (curve == 0) {
            pos->z = 0.0f;
            pos->y = 0.0f;
            pos->x = 0.0f;
            return;
        }
        float segment = curve->as[curve->ccv - 1] / count;
        float segmentStart = index * segment;
        float distance = GRandInRange(segmentStart, segmentStart + segment);
        switch (start->directionKind) {
        default:
            GetPathPosFromS(curve, (QW *)pos, 0, distance);
            break;
        case DIRECTION_ALONG_CURVE:
            GetPathPosFromS(curve, (QW *)pos, (QW *)normal, distance);
            goto normalize;
        case DIRECTION_ACROSS_CURVE: {
            VECTORQUAD tangent;
            GetPathPosFromS(curve, (QW *)pos, &tangent.q, distance);
            *(QW *)normal = CrossProduct(tangent.q, record->vec);
            goto normalize;
        }
        }
        break;
    }
    case START_ON_MESH: {
        EMITMESH *mesh = start->mesh;
        EMITFACE *face; /* unset for a mesh with no faces */
        float areaLeft = GRandInRange(0.0f, 1.0f) * mesh->area;
        for (int faceIndex = 0; faceIndex < mesh->faceCount; faceIndex++) {
            face = &mesh->faces[faceIndex];
            areaLeft -= face->area;
            if (areaLeft <= 0.0f)
                break;
        }
        VECTORQUAD cornerA, cornerB, cornerC;
        cornerA.q = mesh->vertices[face->vertex[0]];
        cornerB.q = mesh->vertices[face->vertex[1]];
        cornerC.q = mesh->vertices[face->vertex[2]];
        float weightA = GRandInRange(0.0f, 1.0f);
        float rest = 1.0f - weightA;
        float weightB = GRandInRange(0.0f, rest);
        float weightC = rest - weightB;
        *(QW *)pos = BlendTriangle(weightA, cornerA.q, weightB, cornerB.q, weightC, cornerC.q);
        if (start->directionKind == DIRECTION_OF_MESH) {
            VECTORQUAD normalA, normalB, normalC;
            normalA.q = mesh->normals[face->vertex[0]];
            normalB.q = mesh->normals[face->vertex[1]];
            normalC.q = mesh->normals[face->vertex[2]];
            *(QW *)normal = BlendTriangle(weightA, normalA.q, weightB, normalB.q, weightC, normalC.q);
            goto normalize;
        }
        break;
    }
    }
    switch (start->directionKind) {
    case DIRECTION_FIXED:
        *(QW *)normal = start->direction;
        break;
    case DIRECTION_FROM_POINT:
        *(QW *)normal = VectorSub(*(QW *)pos, start->direction);
        break;
    case DIRECTION_OF_CAMERA: {
        LO *reference = record->pinfo->plo;
        if (reference != 0) {
            MATRIX3Q *referenceRotation = PmatLoWorld(reference);
            *(QW *)normal = RowDots(referenceRotation->row[0], referenceRotation->row[1], referenceRotation->row[2], RotateVectorByCamera(start->direction, &B_002DDF40));
        } else {
            *(QW *)normal = RotateVectorByCamera(start->direction, &B_002DDF40);
        }
        break;
    }
    default:
        *(QW *)normal = g_2a2da0;
        break;
    }
normalize:
    QW unitNormal;
    NormalizeOrFallback(&unitNormal, *(QW *)normal, g_2a2da0);
    *(QW *)normal = unitNormal;
    QW shapePos = *(QW *)pos;
    *(QW *)pos = VectorAdd(shapePos, ScaleVector(unitNormal, GRandInLm(&start->offset)));
}

/* EMITB from 0x10: the three kinds that say how its particles start */
struct STARTKINDS { int shape, direction, motion; };

/* the start of an EMITB as ConvertSpawnToAnchorSpace reads it: the object it follows and the kinds */
struct EMITO { u8 unknown_0x0[8]; LO **reference; u8 unknown_0xC[4]; STARTKINDS kinds; };

MATRIX4 operator*(const MATRIX4 &, const MATRIX4 &);

extern "C" QW ConvertMatPos(MATRIX4 *, void *, QW);
extern "C" QW ConvertAloVec(MATRIX4 *, void *, QW);
extern "C" QW VelocityXfAtPos(XF *, void *, QW);

/* Carries a place and a velocity from the space of the object the record follows into the world, and adds the object's own velocity: at its
   centre, or at the place itself. */
void ConvertSpawnToAnchorSpace(EMITO *record, VECTOR *pos, VECTOR *velocity)
{
    LO *reference = *record->reference;
    STARTKINDS *kinds = &record->kinds;
    if (reference == 0) return;
    MATRIX4 local;
    XF *transform = (XF *)reference->Slot32(&local);
    MATRIX4 world = transform->matWorld * local;
    *(QW *)pos = ConvertMatPos(&world, 0, *(QW *)pos);
    if (kinds->motion != MOTION_NONE) {
        *(QW *)velocity = ConvertAloVec(&world, 0, *(QW *)velocity);
        if (kinds->motion != MOTION_ROTATION_ONLY) {
            QW point = (kinds->motion == MOTION_OF_POINT) ? *(QW *)pos : transform->matWorld.row[3];
            QW referenceVelocity = VelocityXfAtPos(transform, 0, point);
            *(QW *)velocity = VectorAdd(*(QW *)velocity, referenceVelocity);
        }
    }
}

/* how the directions of a group spread over rings about the normal */
struct EMITVX { int perRing; float tiltStep; float panStep; float tiltMin; float panMin; };

float RadNormalize(float);

/* Lays `count` directions out on rings, the tilt range shared by the rings and a full turn by the directions of one. */
void CalculateEmitvx(int wantedPerRing, LM *tiltRange, int count, EMITVX *rings)
{
    if (wantedPerRing > 0) {
        rings->perRing = (wantedPerRing < count) ? wantedPerRing : count;
    } else
        rings->perRing = count;
    int perRing = rings->perRing;
    int last = count - 1;
    int ringCount = (last + perRing) / perRing;
    float tilt = RadNormalize(tiltRange->gMax - tiltRange->gMin) / (float)ringCount;
    rings->panStep = TWO_PI / (float)rings->perRing;
    rings->tiltStep = tilt;
    rings->tiltMin = tiltRange->gMin + tilt * 0.5f;
    rings->panMin = GRandInRange(0.0f, TWO_PI);
}

/* EMITVX again, under the name ComputeSpawnRingDirection's symbol carries */
struct EMITVX_15AF08 { int perRing; float tiltStep; float panStep; float tiltMin; float panMin; };

extern "C" float RadNormalize__Ff_15AF08(float);
extern "C" QW ComputeDirectionFromAngles_15AF08(float, float, float);
extern "C" void BuildPerpendicularPair_15AF08(QW, QW, QW, QW *);

extern QW g_2a2da0;

extern QW g_2a2db0;

/* The velocity of particle `index`: its place on the rings, moved by up to half a step times the spread, at a random speed, about `direction`. */
void ComputeSpawnRingDirection(EMITVX_15AF08 *rings, float spread, float axisScale, LM *speedRange, QW *direction, int index, QW *velocity)
{
    VECTORQUAD sphere;
    QW basis[2];
    QW axis[1];
    int ring = index / rings->perRing;
    int place = index % rings->perRing;
    float tilt = rings->tiltMin + (float)ring * rings->tiltStep;
    float pan = rings->panMin + (float)place * rings->panStep;
    if (spread != 0.0f) {
        tilt += spread * GRandInRange(-0.5f, 0.5f) * rings->tiltStep;
        pan += spread * GRandInRange(-0.5f, 0.5f) * rings->panStep;
    }
    tilt = RadNormalize__Ff_15AF08(tilt + HALF_PI);
    pan = RadNormalize__Ff_15AF08(pan);
    float speed = GRandInRange(speedRange->gMin, speedRange->gMax);
    sphere.q = ComputeDirectionFromAngles_15AF08(pan, tilt, speed);
    axis[0] = *direction;
    sphere.v.z *= axisScale;
    BuildPerpendicularPair_15AF08(axis[0], g_2a2da0, g_2a2db0, basis);
    *velocity = TransformVector(sphere.q, basis[0], basis[1], axis[0]);
}

/* Chooses a particle's velocity, when it was born (some of its life may have passed) and when it dies, and moves it along by the time skipped. */
void ChooseEmitvVelocityAge(EMITV *motion, EMITVX *rings, EMITO *start, int index,
                           VECTOR *pos, VECTOR *normal, VECTOR *velocity, float *birthTime, float *deathTime)
{
    ComputeSpawnRingDirection((EMITVX_15AF08 *)rings, motion->spread, motion->speed,
                                               (LM *)motion, (QW *)normal, index, (QW *)velocity);
    float now = g_2dded0.t;
    float age = GRandInRange(motion->birth.gMin, motion->birth.gMax);
    *birthTime = now - age;
    *deathTime = (now - age) + motion->duration;
    float skipped = GRandInRange(motion->skip.gMin, motion->skip.gMax);
    VECTORQUAD skippedLanes;
    if (skipped != 0.0f) {
        skippedLanes.q = VectorFromFloat(skipped);
        *(QW *)pos = ScaleAddX(*(QW *)pos, *(QW *)velocity, skippedLanes.q);
    }
}

/* an effect as EmitRips starts it (rip.h's RIP) */
struct SPAWNEDRIP {
    u8 unknown_0x0[0x14];
    /* 0x14 */ float start;
    /* 0x18 */ float lifetime;
    /* 0x1C */ struct ALO *palo;
    u8 unknown_0x20[0x24 - 0x20];
    /* 0x24 */ float sizeRate;      /* the size curve's second and third words */
    /* 0x28 */ float sizeCurvature;
    u8 unknown_0x2C[0x30 - 0x2C];
    /* 0x30 */ QW opacityCurve;
    /* 0x40 */ MATRIX3Q rotation;
    u8 unknown_0x70[0x90 - 0x70];
    /* 0x90 */ QW velocity;
    /* 0xA0 */ EMITDV velocityStep;
    u8 unknown_0xD0[0xEC - 0xD0];
    // RIP's first two virtuals (rip.h): one starts the effect, the other hands it the record
    virtual void Init(QW pos, float scale, int target);
    virtual void ApplyRecord(EMITB *record);
};

extern SW B_003DD490_15B1B0;

extern "C" RIPG *PripgNew(SW *, int);
extern "C" RIP *CreateEffect(SW *, int, RIPG *);
extern "C" void CopyEffectOwnerMargin(RIPG *, EMITB *);
extern "C" void SubscribeLoObject(RIPG *, LO *);
extern "C" MATRIX3Q *PmatLoWorld_15B1B0(LO *);
extern "C" int FIsDlEmpty__FP2DL(DL *);

/* Starts `count` effects of the record's kind in the owner `groups` holds, or in a new one, with the places, velocities and times given. */
void EmitRips(EMITB *record, EMITG *groups, int count, VECTOR *positions, VECTOR *velocities, float *birthTimes, float *deathTimes)
{
    RIPG *owner = 0;
    if (groups != 0 && groups->ppripg != 0)
        owner = *groups->ppripg;
    if (owner == 0) {
        owner = PripgNew(&B_003DD490_15B1B0, record->params.ripgt);
        if (owner == 0)
            return;
        if (groups != 0 && groups->ppripg != 0)
            *groups->ppripg = owner;
        CopyEffectOwnerMargin(owner, record);
        if (groups != 0 && groups->plo != 0)
            SubscribeLoObject(owner, groups->plo);
        if (owner == 0)
            return;
    }
    for (int index = 0; index < count; index++) {
        SPAWNEDRIP *effect = (SPAWNEDRIP *)CreateEffect(&B_003DD490_15B1B0, record->params.kind, owner);
        if (effect == 0)
            break;
        effect->Init(*(QW *)&positions[index], GRandInRange(record->params.gMin, record->params.gMax), record->pinfo->field_0x10);
        if (record->emitrip.field_0x24 != 0.0f || record->emitrip.field_0x28 != 0.0f) {
            effect->sizeRate = record->emitrip.field_0x24;
            effect->sizeCurvature = record->emitrip.field_0x28;
        }
        effect->velocity = *(QW *)&velocities[index];
        effect->start = birthTimes[index];
        effect->lifetime = deathTimes[index] - birthTimes[index];
        effect->opacityCurve = record->emitv.vecRip;
        FillVelocityStep(&effect->velocityStep, record);
        effect->palo = record->pinfo->palo;
        if (record->pinfo->plo != 0)
            effect->rotation = *PmatLoWorld_15B1B0(record->pinfo->plo);
        effect->ApplyRecord(record);
    }
    if (FIsDlEmpty__FP2DL(&owner->rips))
        owner->Remove();
}

extern "C" BLIPG *AcquireParticleSystem(SW *psw);
extern "C" BLIP *AcquireParticleChunk(SW *psw, BLIPG *pblipg);
extern "C" void ApplySpawnRecordLook(BLIPG *pblipg, EMITB *pemitb);
extern "C" float GRandInRange(float low, float high);

/* Adds `count` particles to the system `groups` holds, or to a new one, filling its chunks one after the other. */
void EmitBlips(EMITB *record, EMITG *groups, int count, VECTOR *positions, VECTOR *velocities, float *birthTimes, float *deathTimes,
               VECTOR *endVelocities, VECTOR *endPositions)
{
    BLIPG *blipg = 0;
    if (groups != 0 && groups->ppblipg != 0)
        blipg = *groups->ppblipg;
    if (blipg == 0) {
        blipg = AcquireParticleSystem(&B_003DD490);
        if (blipg == 0)
            return;
        if (groups != 0 && groups->ppblipg != 0)
            *groups->ppblipg = blipg;
        ApplySpawnRecordLook(blipg, record);
        if (groups != 0 && groups->plo != 0)
            blipg->SubscribeObject(groups->plo);
        if (blipg == 0)
            return;
    }
    BLIP *chunk = (BLIP *)blipg->dlBlips.head;
    int index = 0;
    while (index < count && (chunk != 0 || (chunk = AcquireParticleChunk(&B_003DD490, blipg)) != 0)) {
        BLIPBUF *otherBank = &chunk->buffers[1];
        for (u32 slot = chunk->cblipe; slot < BLIPS_PER_CHUNK && index < count; index++, slot++) {
            VECTOR *pos = &chunk->buffers[0].pos[slot];
            VECTOR *velocity = &chunk->buffers[0].vel[slot];
            BLIPROW *row = &chunk->buffers[0].row[slot];
            *pos = positions[index];
            pos->w = birthTimes[index];
            *velocity = velocities[index];
            velocity->w = deathTimes[index];
            memset(row, 0, sizeof(BLIPROW));
            row->frame = NRandInRange(0, blipg->hasColor - 1);
            if (blipg->fEven != 0)
                row->frame &= ~1u;
            if (record->params.oidA != 0)
                row->row = NRandInRange(0, blipg->cqwTexture - 1);
            if (blipg->blipok == BLIP_KIND_SPINNING) {
                LM *spinRange = (LM *)&record->params.blipAngle;
                row->angle = GRandInRange(spinRange->gMin, spinRange->gMax);
                if (record->params.payload == 0) {
                    if (LaneXMoved(DotProduct(B_002DDF40.mat.row[1], *(QW *)velocity)) > 0.0f)
                        row->angle = -row->angle;
                }
                if (record->params.field_0x34Word != 0)
                    row->spin = GRandInRange(-PI, PI);
            }
            if (blipg->mode == BLIP_MOTION_CURVE) {
                BLIPSPR *flightEnd = &((BLIPSPR *)chunk->psp)[slot];
                flightEnd->vel = endVelocities[index];
                flightEnd->pos = endPositions[index];
            }
            otherBank->pos[slot] = *pos;
            otherBank->vel[slot] = *velocity;
            otherBank->row[slot] = *row;
            chunk->cblipe++;
            blipg->cblipe++;
        }
        chunk = (BLIP *)chunk->dle.next;
    }
}

/* the arrays a group is generated into, and whether its places are given in the space of the object the record follows */
struct EMITGEN { VECTOR *positions; VECTOR *velocities; float *birthTimes; float *deathTimes; int toWorld; };

/* the frame an emitter's particles start in (EMITB::pxfr, EXPLSO::pxfr): position, rotation, velocity and angular velocity */
struct XFR {
    /* 0x00 */ QW pos;
    /* 0x10 */ MATRIX3Q mat;
    /* 0x40 */ union { QW velocity; VECTOR vecVelocity; };
    /* 0x50 */ union { QW angularVelocity; VECTOR vecAngularVelocity; };
};

extern "C" void *AllocateBackMemory(ALLOCREQ *);

void CalculateEmitvx(int perRing, LM *tiltRange, int count, EMITVX *rings);

extern "C" void ChooseSpawnPosition(EMITB *record, int index, int count, VECTOR *pos, VECTOR *normal);

void ChooseEmitvVelocityAge(EMITV *motion, EMITVX *rings, EMITO *start, int index, VECTOR *pos, VECTOR *normal, VECTOR *velocity,
                            float *birthTime, float *deathTime);

void ConvertSpawnToAnchorSpace(EMITO *record, VECTOR *pos, VECTOR *velocity);

static inline ALLOCREQ *Aligned(ALLOCREQ *request)
{
    request->cbAlign = 0x10;
    return request;
}

static inline void *PvAllocStack(int size)
{
    ALLOCREQ request;
    request.cb = size;
    return AllocateBackMemory(Aligned(&request));
}

/* Allocates the new particles' positions, velocities and times, chooses them, and carries them into the emitter's moving frame. */
void OriginateParticles(int count, EMITB *record, EMITGEN *group)
{
    group->positions = (VECTOR *)PvAllocStack(count * sizeof(VECTOR));
    group->velocities = (VECTOR *)PvAllocStack(count * sizeof(VECTOR));
    group->birthTimes = (float *)PvAllocStack(count * sizeof(float));
    group->deathTimes = (float *)PvAllocStack(count * sizeof(float));
    VECTOR normal;
    EMITVX rings;
    CalculateEmitvx(record->emitv.cParticlePerRing, &record->emitv.lmTilt, count, &rings);
    for (int index = 0; index < count; index++) {
        ChooseSpawnPosition(record, index, count, group->positions + index, &normal);
        ChooseEmitvVelocityAge(&record->emitv, &rings, (EMITO *)&record->emitok, index, group->positions + index, &normal, group->velocities + index,
                               group->birthTimes + index, group->deathTimes + index);
        XFR *frame = record->pxfr;
        if (frame != 0) {
            MATRIX3Q *rotation = &frame->mat;
            QW *pos = (QW *)(index * sizeof(QW) + (uptr)group->positions);
            *pos = VectorAdd(TransformVector(*pos, rotation->row[0], rotation->row[1], rotation->row[2]), frame->pos);
            QW *velocity = (QW *)(index * sizeof(QW) + (uptr)group->velocities);
            QW arm = VectorSub(*(QW *)(index * sizeof(QW) + (uptr)group->positions), frame->pos);
            QW swing = CrossProduct(frame->angularVelocity, arm);
            *velocity = VectorAdd(VectorAdd(TransformVector(*velocity, rotation->row[0], rotation->row[1], rotation->row[2]), frame->velocity), swing);
        }
        if (group->toWorld != 0)
            ConvertSpawnToAnchorSpace((EMITO *)record, group->positions + index, group->velocities + index);
    }
}

extern "C" int FFloatsNear__Ffff(float, float, float);
extern "C" void PredictXfTransform(void *, void *, float, MATRIX4 *, MATRIX4 *);

void OriginateParticles(int, EMITB *, EMITGEN *);

static inline QW TransformPointByMatrix(QW point, const MATRIX4 &matrix)
{
    return TransformPoint(point, matrix.row[0], matrix.row[1], matrix.row[2], matrix.row[3]);
}

/* Generates the ends the particles of a group fly to, from the record of the emitter they end at: each one's place and velocity are carried by
   the transform that emitter is predicted to have when the particle dies, then the velocity is reversed. */
void OriginateSplineSinkParticles(int count, EMITB *record, EMITGEN &starts, EMITGEN &ends)
{
    EMITTER *endEmitter = (EMITTER *)record->pinfo->palo; /* a spline sink keeps the emitter its particles end at here */
    LO *savedReference = endEmitter->pemitb->pinfo->plo;
    if (savedReference == 0)
        endEmitter->pemitb->pinfo->plo = endEmitter->psoParent;
    ends.toWorld = 0;
    OriginateParticles(count, endEmitter->pemitb, &ends);
    float lastTimeLeft = 3.4028235e38f;
    endEmitter->pemitb->pxfr = 0;
    MATRIX4 posMatrix;
    MATRIX4 velocityMatrix;
    MATRIX4 accelerationMatrix;
    MATRIX4 restMatrix;
    MATRIX4 localMatrix;
    void *transform = endEmitter->Slot32(&localMatrix);
    restMatrix = localMatrix;
    for (int index = 0; index < count; index++) {
        float deathTime = starts.deathTimes[index];
        float timeLeft = deathTime - g_2dded0.t;
        int motionKind = endEmitter->pemitb->emitvk;
        if (!FFloatsNear__Ffff(timeLeft, lastTimeLeft, 0.0001f)) {
            lastTimeLeft = timeLeft;
            PredictXfTransform(transform, 0, timeLeft, &posMatrix, 0);
            posMatrix = posMatrix * restMatrix;
            if (motionKind != MOTION_NONE) {
                PredictXfTransform(transform, 0, timeLeft, &velocityMatrix, &accelerationMatrix);
                velocityMatrix = velocityMatrix * localMatrix;
                accelerationMatrix = accelerationMatrix * localMatrix;
            }
        }
        *(QW *)&ends.positions[index] = TransformPointByMatrix(*(QW *)&ends.positions[index], posMatrix);
        if (motionKind != MOTION_NONE) {
            const MATRIX3Q *rotation = (const MATRIX3Q *)&velocityMatrix;
            *(QW *)&ends.velocities[index] = TransformVector(*(QW *)&ends.velocities[index], rotation->row[0], rotation->row[1], rotation->row[2]);
            if (motionKind != MOTION_ROTATION_ONLY) {
                VECTORQUAD pos;
                pos.q = motionKind == MOTION_OF_POINT ? *(QW *)&ends.positions[index] : velocityMatrix.row[3];
                *(QW *)&ends.velocities[index] = VectorAdd(*(QW *)&ends.velocities[index], TransformPointByMatrix(pos.q, accelerationMatrix));
            }
        }
        *(QW *)&ends.velocities[index] = ScaleVector(*(QW *)&ends.velocities[index], -1.0f);
    }
    endEmitter->pemitb->pinfo->plo = savedReference;
}

/* Makes `count` effects or particles as the record says, in the groups given or in new ones. */
void EmitParticles(int count, EMITB *record, EMITG *groups)
{
    if (count == 0) return;
    EMITGEN starts;
    char frame[0x10];
    EMITGEN ends;
    CStackFrame_Construct(frame);
    starts.toWorld = 1;
    OriginateParticles(count, record, &starts);
    if (record->emitpk == SPAWN_EFFECTS) {
        EmitRips(record, groups, count, starts.positions, starts.velocities, starts.birthTimes, starts.deathTimes);
    } else {
        if (record->params.blipmk == BLIP_MOTION_CURVE) {
            OriginateSplineSinkParticles(count, record, starts, ends);
        } else {
            ends.positions = 0;
            ends.velocities = 0;
        }
        EmitBlips(record, groups, count, starts.positions, starts.velocities, starts.birthTimes, starts.deathTimes, ends.positions, ends.velocities);
    }
    CStackFrame_Destructor(frame, 2);
}

/* Starts `count` effects at a point, about a direction, without a record of the level's: a new one is made from the look and motion given. */
extern "C" void SpawnEffectsAt(QW pos, QW direction, int count, EMITRIP *look, EMITV *motion, EMITBINFO *references, RIPG **owner, LO *listener)
{
    EMITB record;
    EMITG groups;
    InitSpawnRecord(&record);
    memset(&groups, 0, sizeof(EMITG));
    record.pos = pos;
    record.vec = direction;
    record.emitv = *motion;
    record.pinfo = references;
    groups.ppripg = owner;
    groups.plo = listener;
    record.emitpk = SPAWN_EFFECTS;
    record.emitrip = *look;
    EmitParticles(count, &record, &groups);
}

INCLUDE_ASM(0X15BF38);

extern "C" VECTOR g_2a2dc0;

/* Fills what changes a velocity over time from a record: acceleration, curl about an axis, damping. */
extern "C" void FillVelocityStep(EMITDV *velocityStep, EMITB *record)
{
    *(QW *)velocityStep->acc = record->emitv.direction;
    NormalizeOrFallback(&velocityStep->axis, &record->emitv.axis, *(QW *)&g_2a2dc0);
    velocityStep->swCurl = record->emitv.field_0x30;
    velocityStep->damp = record->emitv.field_0x08;
}

extern const MATRIX4 RO_002A2D30; /* the identity matrix */

MATRIX3Q LoadRotateMatrixRad(QW axis, float rad);

extern "C" MATRIX4 c15BFD8__ml__FRC7MATRIX4T0(const MATRIX4 &, const MATRIX4 &);

/* the scale is a VU_FLOAT, one quadword passed by value: a VectorHolder has the same layout */
extern "C" MATRIX4 c15BFD8__ml__FRC7MATRIX4G8VU_FLOAT(const MATRIX4 &matrix, VectorHolder scale);

/* the last frame's length of a clock */
// steer-ok: retail computes the address of g_2dded0.dt again at each use; reading the field directly scores 28
static inline const f32 &StepSeconds(const CLOCK *clock)
{
    return clock->dt;
}

/* The transform a particle's velocity goes through in one frame: its curl about the axis plus damping and acceleration over the step. */
extern "C" MATRIX4 BuildVelocityStepMatrix(EMITDV *velocityStep) return result
{
    MATRIX4 damp = RO_002A2D30;
    float curlRate = velocityStep->swCurl;
    float damping = velocityStep->damp;
    damp.mat[0][0] = damping;
    damp.mat[1][1] = damping;
    damp.mat[2][2] = damping;
    damp.mat[3][0] = velocityStep->acc[0];
    damp.mat[3][1] = velocityStep->acc[1];
    damp.mat[3][2] = velocityStep->acc[2];
    MATRIX4 rotate = RO_002A2D30;
    MATRIX4 *rotation = &rotate;
    if (curlRate != 0.0f) {
        MATRIX3Q curlRotation = LoadRotateMatrixRad(velocityStep->axis, curlRate * StepSeconds(&g_2dded0));
        rotation->row[0] = curlRotation.row[0];
        rotation->row[1] = curlRotation.row[1];
        rotation->row[2] = curlRotation.row[2];
    }
    MATRIX4 scaled;
    scaled = c15BFD8__ml__FRC7MATRIX4G8VU_FLOAT(c15BFD8__ml__FRC7MATRIX4T0(rotate, damp), VectorHolderLoadWord((const u32 *)&StepSeconds(&g_2dded0)));
    for (int index = 0; index < 4; index++)
        result.row[index] = VectorAdd(rotation->row[index], scaled.row[index]);
}

/* Sends an explosion an empty message. */
void SendEmptyMessage(EXPL *target)
{
    EXPLSO message;
    memset(&message, 0, sizeof(message));
    target->ExplodeExplso(&message);
}

/* Sends an explosion a message with the words `given` says. */
extern "C" void SendTwoVectorMessage(EXPL *target, unsigned given, ALO *reference, QW direction, QW pos,
                                                               float scale, float percent)
{
    EXPLSO message;
    message.grfexpl = given;
    message.palo = reference;
    message.g = scale;
    message.uPercent = percent;
    message.vec = direction;
    message.pos = pos;
    target->ExplodeExplso(&message);
}

extern "C" {
/* An EXPL does nothing when it is sent a message; its subclasses do. */
void ExplodeExplExplso(void) {
}
}

// class 31 (expl.h): an EXPL holding a list of explosions, which LoadGroupMembers loads and CopyGroupMembers clones
struct EXPLG : EXPL {
    /* 0xE0 */ s32 cexpl;   /* LoadGroupMembers, CopyGroupMembers: how many of the objects it keeps */
    /* 0xE4 */ LO **apexpl; /* LoadGroupMembers, CopyGroupMembers: the objects themselves (EXPLs, cloned with the group) */
};

extern "C" void LoadXfmFromBrx(EXPLG *, void *);
extern "C" PLOARRAY *InitPloarray(PLOARRAY *);
extern "C" void LoadPloarrayFromBrx(EXPLG *, void *, PLOARRAY *);
extern "C" void *AllocateZeroedFrontMemory(ALLOCREQ *);
extern "C" int FIsBasicDerivedFrom(LO *, int);

void LoadGroupMembers(EXPLG *pexplg, void *pbis) __asm__("LoadGroupMembers");

#define LO_FLAG_IN_GROUP 0x200000000000000UL

/* Reads a group from the level file and keeps the explosions among its objects; the others are taken out of the world. */
void LoadGroupMembers(EXPLG *group, void *stream)
{
    char frame[16];
    PLOARRAY objects;
    ALLOCREQ requestStorage;
    LoadXfmFromBrx(group, stream);
    CStackFrame_Construct(frame);
    InitPloarray(&objects);
    LoadPloarrayFromBrx(group, stream, &objects);
    ALLOCREQ *request = &requestStorage;
    request->cb = objects.cplo * sizeof(LO *);
    request->cbAlign = 0x10;
    group->apexpl = (LO **)AllocateZeroedFrontMemory(request);
    for (int index = 0; index < objects.cplo; index++) {
        LO *object = objects.aplo[index];
        object->grfo |= LO_FLAG_IN_GROUP;
        if (FIsBasicDerivedFrom(object, CID_EXPL) == 0) {
            object->Remove();
        } else {
            group->apexpl[group->cexpl++] = object;
        }
    }
    CStackFrame_Destructor(frame, 2);
}

extern "C" {
s32 func_0015C310(EMITTER *emitter, EMITB **out) {
    *out = emitter->pemitb;
    return emitter->ensured;
}
}

extern "C" void CloneXfm(EXPLG *, EXPLG *);
extern "C" void *PvAllocSwCopyImpl__FiPv_15C320(ALLOCREQ *, void *);
extern "C" LO *PloCloneLo(LO *, void *);

/* A copy of a group gets copies of its members. */
extern "C" void CopyGroupMembers(EXPLG *group, EXPLG *source)
{
    CloneXfm(group, source);
    ALLOCREQ request;
    request.cb = group->cexpl * sizeof(LO *);
    request.cbAlign = 0x10;
    group->apexpl = (LO **)PvAllocSwCopyImpl__FiPv_15C320(&request, group->apexpl);
    for (int index = 0; index < group->cexpl; index++)
        group->apexpl[index] = PloCloneLo(group->apexpl[index], group->psoParent);
}

extern "C" MATRIX4 InvertMatrix4Affine(MATRIX4 *);

MATRIX4 operator *(const MATRIX4 &, const MATRIX4 &);

static inline void ClearVector(VECTOR *vector)
{
    vector->x = vector->y = vector->z = 0.0f;
}

/* Passes a message on to every member, each with the frame it has relative to the group (within the frame of the message, if it has one). */
extern "C" void BroadcastMessageToMembers(EXPLG *group, EXPLSO *message)
{
    EXPLSO passed = *message;
    XFR memberFrame;
    MATRIX4 relative;
    passed.grfexpl |= MESSAGE_FRAME;
    passed.pxfr = &memberFrame;
    if ((passed.grfexpl & MESSAGE_OBJECT) == 0) {
        passed.grfexpl |= MESSAGE_OBJECT;
        passed.palo = (ALO *)group;
    }
    for (int index = 0; index < group->cexpl; index++) {
        EXPL *member = (EXPL *)group->apexpl[index];
        relative = InvertMatrix4Affine(&group->matLocal) * member->matLocal;
        QW row0 = relative.row[0];
        QW row3 = relative.row[3];
        QW *rows = relative.row;
        if (message->grfexpl & MESSAGE_FRAME) {
            XFR *frame = message->pxfr;
            MATRIX3Q *rotation = &frame->mat;
            memberFrame.mat = TransformRows3(*(MATRIX3Q *)rows, *rotation);
            memberFrame.pos = VectorAdd(frame->pos, TransformVectorRowsFirst(row3, rotation->row[0], rotation->row[1], rotation->row[2]));
            memberFrame.velocity = frame->velocity;
            memberFrame.angularVelocity = frame->angularVelocity;
        } else {
            memberFrame.mat.row[0] = row0;
            memberFrame.mat.row[1] = rows[1];
            memberFrame.mat.row[2] = rows[2];
            memberFrame.pos = row3;
            ClearVector(&memberFrame.vecVelocity);
            ClearVector(&memberFrame.vecAngularVelocity);
        }
        member->ExplodeExplso(&passed);
    }
}

extern "C" void UnsubscribeLoObject_15C5C8(void *object, void *owner);

/* Forgets a group of effects or particles that ended. */
extern "C" void HandleExplsMessage(EXPLS *spawner, s32 message, void *sender) {
    if (message == MESSAGE_OBJECT_REMOVED) {
        if (sender == spawner->pripg) {
            UnsubscribeLoObject_15C5C8(sender, spawner);
            spawner->pripg = 0;
        } else if (sender == spawner->pblipg) {
            UnsubscribeLoObject_15C5C8(sender, spawner);
            spawner->pblipg = 0;
        }
    }
}

extern "C" void ExplodeExplsExplso(EXPLS *spawner, EXPLSO *message)
{
    spawner->FireExplso(message);
}

extern "C" {
s32 NewSfx__FPP3SFX();

/* The sound description of an EXPLS, made when it has none. */
s32 GetOrCreateSoundParams(EXPLS *spawner) {
    if (spawner->pambdesc == 0) {
        spawner->pambdesc = (AMBDESC *)NewSfx__FPP3SFX();
    }
    return (s32)(sptr)spawner->pambdesc;
}
}

struct LM_15C690 { float gMin; float gMax; };

VU_VECTOR operator*(VU_FLOAT vuf, VU_VECTOR vuv);

float GLimitLm(LM_15C690 *range, float value);

extern "C" float GRandInRange(float gLow, float gHigh);
extern "C" VECTOR *__as__6VECTORG9VU_VECTOR(VECTOR *pvector, VU_VECTOR vuv);
extern "C" QW ConvertAloPos(void *paloFrom, void *paloTo, QW pos);

struct AMB;

extern LM_15C690 D_002BDEC0; /* the limits of what a message's scale does to the speed */

extern "C" AMB *NewEmitter(int sfx);
extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" void SetAmbPos(AMB *pamb, QW pos);
extern "C" void SetAmbRange(AMB *pamb, float lmMin, float lmMax);
extern "C" void SetAmbVolume(AMB *pamb, float uVolume);
extern "C" void SetAmbPitch(AMB *pamb, float uPitch);

#ifdef __mips__
static inline float GMax(float first, float second) { return first >? second; }
#else
static inline float GMax(float first, float second) { return first > second ? first : second; } /* host: GCC 2.95 has no >? on clang */
#endif

/* Spawns what the EXPLS's record says, with the words a message gives in place of the record's: how many, the object, the direction, the place or
   frame, the scale. Then makes its sound in the middle of where they started. */
void FireExplsExplso(EXPLS *spawner, EXPLSO *message)
{
    EMITBINFO references = *spawner->pemitb->pinfo;
    EMITB record = *spawner->pemitb;
    EMITG ownGroups;
    EMITG *groups;
    VECTORQUAD pos;
    VECTORQUAD half;
    record.pinfo = &references;
    int count;
    if (message->grfexpl & MESSAGE_COUNT)
        count = message->cparticle;
    else
        count = (int)GRandInRange(spawner->lmcParticle.gMin, spawner->lmcParticle.gMax);
    if (message->grfexpl & MESSAGE_OBJECT)
        references.plo = message->palo;
    if (message->grfexpl & MESSAGE_DIRECTION)
        record.vec = message->vec;
    if (message->grfexpl & MESSAGE_POINT) {
        record.pos = message->pos;
        record.emitok = START_AT_POINT;
    } else if (message->grfexpl & MESSAGE_FRAME) {
        record.pxfr = message->pxfr;
    }
    if ((message->grfexpl & MESSAGE_SCALE) && record.emitpk == SPAWN_PARTICLES) {
        float scale;
        if (message->g == 0.0f)
            scale = message->uPercent * 0.01f;
        else
            scale = message->g;
        if (scale < 1.0f)
            count = (int)(count * scale);
        else
            count = (int)(count / scale);
        int least = (int)spawner->lmcParticle.gMax / 2;
        if (least >= count)
            count = least;
        float speedScale = GLimitLm(&D_002BDEC0, scale);
        record.lmSpeed.gMin *= speedScale;
        record.lmSpeed.gMax *= speedScale;
        scale = GMax(0.5f, scale);
        __as__6VECTORG9VU_VECTOR(&record.params.vecScale, VU_FLOAT(scale) * VU_VECTOR(record.params.vecScale));
    }
    if (record.emitpk == SPAWN_EFFECTS) {
        if (message->grfexpl & MESSAGE_EFFECT_SCALE)
            record.params.gMax = record.params.gMin = message->g;
        if (message->grfexpl & MESSAGE_TARGET)
            record.pinfo->field_0x10 = message->field_0x30;
    }
    if (spawner->fEmitg) {
        ownGroups.ppblipg = &spawner->pblipg;
        ownGroups.ppripg = &spawner->pripg;
        ownGroups.plo = spawner;
        groups = &ownGroups;
    } else {
        groups = 0;
    }
    if (references.plo == 0 && record.emitok != START_ON_CURVE && !(message->grfexpl & (MESSAGE_FRAME | MESSAGE_SCALE)))
        references.plo = spawner;
    EmitParticles(count, &record, groups);
    if (spawner->pambdesc) {
        switch (record.emitok) {
        case START_AT_POINT:
            pos.q = record.pos;
            break;
        case START_IN_BOX:
            half.q = VectorFromFloat(0.5f);
            {
                QW *corners = record.apos;
                QW high = corners[1];
                QW low = corners[0];
                pos.q = BlendX(half.q, low, half.q, high);
            }
            break;
        case START_ON_CURVE:
            pos.q = *record.pinfo->pobj->ppos;
            break;
        case START_ON_MESH:
            pos.q = record.apos[2];
            break;
        }
        XFR *frame = record.pxfr;
        if (frame) {
            MATRIX3Q *rotation = &frame->mat;
            pos.q = VectorAdd(TransformVector(pos.q, rotation->row[0], rotation->row[1], rotation->row[2]), frame->pos);
        }
        pos.q = ConvertAloPos(references.plo, 0, pos.q);
        AMB *sound = NewEmitter(spawner->pambdesc->sfx);
        SetEmitterUnpositioned(sound, 0);
        SetAmbPos(sound, pos.q);
        SetAmbRange(sound, spawner->pambdesc->lmRange.gMin, spawner->pambdesc->lmRange.gMax);
        SetAmbVolume(sound, spawner->pambdesc->uVolume);
        SetAmbPitch(sound, spawner->pambdesc->uPitch);
    }
}

// The brace initialisers below make this file's static initializer. g_2de5b0 is the same object as B_002DE5B0.
extern "C" {
extern VECTOR g_2a2dd0;
extern VECTOR g_2a2da0_15CAD8;
extern VECTOR g_2a2dc0;
extern int B_002DD2E0, B_002DD2E4, B_002DD2E8, B_002DD2EC, B_002DD2F0, B_002DD2F4;
extern char B_004520A8[], B_004520D0[], B_004520F8[], B_00452120[], B_00452148[], B_00452170[];
void *CreateSlotheapSwAlign(void *, int, int, int);
}
// data-ok: .bss in retail (zero), filled by this file's static initializer below
STARTDEFAULTS B_002DE5B0 = {0, -1, {g_2a2dd0}, g_2a2da0_15CAD8};
// data-ok: .bss in retail (zero), filled by this file's static initializer below
MOTIONDEFAULTS B_002DE5F0 = {{750.0f, 750.0f, -1.0f, 1.0f}, {0.0f, 0.0f, -1500.0f, 0.0f}, g_2a2dc0, 0.0f, 200, 1.0f, 1.0f, 0, 0, {1.0f, 0.0f, -1.0f, 0.0f}};
// The counted static objects of the slot heaps' header: the first file to run creates each heap.
#define SLOTHEAP_INIT(owner, useCount, heap, slotSize, slots) struct owner { owner() { if (++useCount == 1) CreateSlotheapSwAlign(heap, slotSize, slots, 0x10); } }; static owner s_##owner;
SLOTHEAP_INIT(SLOTHEAP_INIT_A8, B_002DD2E0, B_004520A8, PAIR_SIZE, 0x2000)
SLOTHEAP_INIT(SLOTHEAP_INIT_D0, B_002DD2E4, B_004520D0, VARB_SIZE, 0x800)
SLOTHEAP_INIT(SLOTHEAP_INIT_F8, B_002DD2E8, B_004520F8, FRAME_SIZE, 0x200)
SLOTHEAP_INIT(SLOTHEAP_INIT_120, B_002DD2EC, B_00452120, PROC_SIZE, 0x800)
SLOTHEAP_INIT(SLOTHEAP_INIT_148, B_002DD2F0, B_00452148, SIDEBAG_SIZE, 0xC8)
SLOTHEAP_INIT(SLOTHEAP_INIT_170, B_002DD2F4, B_00452170, METHOD_SIZE, 0x100)
