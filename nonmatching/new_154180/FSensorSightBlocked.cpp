// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct ALLOCREQ1545F0 { int cb; int cbAlign; };
struct LOCALS1545F0 {
    char frame[0x10];
    ALLOCREQ1545F0 req;
    int pad0[2];
    int cgeom;
    int apso;
    int pad1[2];
    QW spillMin;
    QW spillMax;
};
struct SENSOR { char pad[0xF8]; int flags; };
extern "C" char B_003DD490;
extern "C" QW D_002BDBF0[1];
extern "C" void CStackFrame_Construct(void *);
extern "C" void CStackFrame_Destructor(void *, int);
extern "C" QW func_00153E60(void);
extern "C" void *PvAllocStackImpl__Fi(void *);
extern "C" QW ConvertAloPos(void *, int, QW);
extern "C" int FFilterSensorSight(void *, void *);
extern "C" int FFilterSensorBasic(void *, void *);
extern "C" void bevy_camera_follow_push_out(void *, QW, QW, void *, void *, int *, int *);
extern "C" void *PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(int, QW, QW, int, int, int);
extern "C" int FSensorSightBlocked(SENSOR *sensor, void *plo)
{
    LOCALS1545F0 l;
    CStackFrame_Construct(l.frame);
    QW anchor = func_00153E60();
    l.req.cbAlign = 0x10;
    l.req.cb = 0x10;
    QW *probes = (QW *)PvAllocStackImpl__Fi(&l.req);
    l.spillMin = anchor;
    l.spillMax = anchor;
    for (int i = 0; i < 1; i++) {
        QW pos = ConvertAloPos(plo, 0, D_002BDBF0[i]);
        probes[i] = pos;
        l.spillMax = VectorMaxXyz(l.spillMax, pos);
        l.spillMin = VectorMiniXyz(l.spillMin, pos);
    }
    void *filter = (void *)FFilterSensorSight;
    if (sensor->flags & 4) filter = (void *)FFilterSensorBasic;
    bevy_camera_follow_push_out(&B_003DD490, l.spillMin, l.spillMax, filter, sensor, &l.cgeom, &l.apso);
    int i = 0;
    while (i < 1) {
        if (!PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(0, anchor, probes[i], l.cgeom, l.apso, 0)) break;
        i++;
    }
    CStackFrame_Destructor(l.frame, 2);
    return i >= 1;
}
