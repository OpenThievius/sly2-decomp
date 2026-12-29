// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ps2inline.h"
#include "vu0inline.h"

#include "stepguard.h"
struct SW;

/* an object in reach, with the state the sensor already had for it */
struct SENSEDCAND { float distance; int *pcid; LO *plo; int state; float tState; int unused; };
extern "C" {
int AddGuardSensedObject(STEPGUARD *, LO *, int);
int CploFindSwObjectsByClass(SW *psw, int grffso, int cid, LO *ploContext, int cploMax, LO **aplo);
u64 GrfsgsFromSgs(int);
SENSORENTRY *PentryFindSensorLo(SENSOR *, LO *);
struct LO;
s128 PosLoWorld(LO *plo);
void SetAlertState(ALERT *, int);
void UpdateSensorEntries(SENSOR *);
void qsort(void *, int, int, int (*)(const void *, const void *));
int CompareSensorCandidate(const void *, const void *);
extern u64 g_grfsgsSensorMask;
extern int B_003DD488;
extern SW g_sw;
extern float D_FLT_002C3D04;
extern float D_FLT_002C3D08;
extern float D_FLT_002C3D0C;
}

extern "C" void UpdateGuardSensor(STEPGUARD *guard)
{
    SENSEDCAND acand[0x40];
    LO *aplo[0x100];
    if (B_003DD488 == 0) {
        u64 grfsgs0x05 = GrfsgsFromSgs(5);
        u64 grfsgs0x06 = GrfsgsFromSgs(6);
        u64 grfsgs0x17 = GrfsgsFromSgs(0x17);
        u64 grfsgs0x07 = GrfsgsFromSgs(7);
        u64 grfsgs0x10 = GrfsgsFromSgs(0x10);
        u64 grfsgs0x01 = GrfsgsFromSgs(1);
        u64 grfsgs0x16 = GrfsgsFromSgs(0x16);
        u64 grfsgs0x2A = GrfsgsFromSgs(0x2A);
        B_003DD488 = 1;
        g_grfsgsSensorMask = grfsgs0x05 | grfsgs0x06 | grfsgs0x17 | grfsgs0x07 | grfsgs0x10 | grfsgs0x01 | grfsgs0x16 | grfsgs0x2A;
    }
    if (guard->grfsgs & g_grfsgsSensorMask)
        return;
    if (guard->cgroup != 0) {
        int count = 0;
        for (int icid = 0; icid < guard->cgroup; icid++) {
            int *pcid = &guard->agroup[icid];
            int cplo = CploFindSwObjectsByClass(&g_sw, 0x505, *pcid, 0, 0x100, aplo);
            for (int iplo = 0; iplo < cplo; iplo++) {
                LO *other = aplo[iplo];
                if (other == guard)
                    continue;
                QW posSelf = PosLoWorld(guard);
                QW posOther = PosLoWorld(other);
                float distance = LaneX(SqrtX(SquaredLengthXy(VectorSub(posSelf, posOther))));
                if (distance < D_FLT_002C3D04 && (unsigned)count < 0x40) {
                    SENSEDCAND *cand = &acand[count];
                    SENSOR *sensor = guard->psensor;
                    cand->distance = distance;
                    cand->state = -1;
                    cand->pcid = pcid;
                    cand->plo = other;
                    cand->tState = -3.4028235e38f;
                    count++;
                    for (int ientry = sensor->centry - guard->csensed; ientry < guard->psensor->centry; ientry++) {
                        SENSORENTRY *entry = &guard->psensor->aentry[ientry];
                        if (entry->plo == cand->plo) {
                            cand->state = entry->state;
                            cand->tState = entry->tState;
                            break;
                        }
                    }
                }
            }
        }
        qsort(acand, count, sizeof(SENSEDCAND), CompareSensorCandidate);
        guard->psensor->centry -= guard->csensed;
        guard->csensed = 0;
        for (int icand = 0; icand < count; icand++) {
            SENSEDCAND *cand = &acand[icand];
            /* the third argument, append, is only tested for nonzero */
            if (AddGuardSensedObject(guard, cand->plo, (sptr)cand->pcid) != 0) {
                int state = cand->state;
                guard->csensed++;
                if (state != -1) {
                    SENSORENTRY *last = &guard->psensor->aentry[guard->psensor->centry - 1];
                    last->state = state;
                    last->tState = cand->tState;
                }
            }
        }
    }
    UpdateSensorEntries(guard->psensor);
    if (guard->palert == 0)
        return;
    SENSORENTRY *hit = PentryFindSensorLo(guard->psensor, guard->palert->palo);
    if (hit == 0)
        return;
    switch (hit->state) {
    case 1:
        SetAlertState(guard->palert, 1);
        break;
    case 2: {
        QW posTarget = PosLoWorld(guard->palert->palo);
        QW posSelf = PosLoWorld(guard);
        int near = 0;
        QW delta = VectorSub(posTarget, posSelf);
        float distance = LaneX(SqrtX(SquaredLengthXy(delta)));
        if (distance < D_FLT_002C3D08 && __builtin_fabsf(LaneZInGeneralRegister(delta)) < D_FLT_002C3D0C)
            near = 1;
        if (near)
            SetAlertState(guard->palert, 2);
        break;
    }
    }
}
