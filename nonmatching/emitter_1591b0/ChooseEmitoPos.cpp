// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "emitter.h"
#include "emitmesh.h"
#include "crv.h"
#include "cm.h"

/* the part of an EMITB from 0x10 that says where its particles start: the position kind and its data, the normal kind and its vector */
struct EMITO {
    /* 0x00 */ s32 emitok;
    /* 0x04 */ s32 emitnk;
    u8 unknown_0x8[0xC];
    /* 0x14 */ LM lmOffset;         /* how far along its normal a particle starts */
    u8 unknown_0x1C[0x4];
    union {
        /* 0x20 */ QW pos;          /* emitok 0 */
        EMITBBOX *pbox;             /* emitok 1 */
        EMITMESH *pemitmesh;        /* emitok 3 */
    };
    /* 0x30 */ QW vec;              /* the normal, or the centre it points away from */
};

extern "C" {
extern QW g_2a2da0;
float GRandInRange(float, float);
void GetPathPosFromS(CRV *, QW *, QW *, float);
MATRIX3Q *PmatLoWorld(LO *);
void ChooseEmitoPos(EMITB *pemitb, int iParticle, int cParticle, VECTOR *pposRet, VECTOR *pnormalRet);
}

union VU_SCALE { QW q; VECTOR v; };

/* *presult = the unit vector of `vector`, or the fallback when it is shorter than 0.0001 */
static inline void NormalizeOrFallback(QW *presult, QW vector, QW fallback)
{
    QW length = SqrtX(SquaredLength(vector));
    if (LaneXMoved(length) < 0.0001f)
        *presult = fallback;
    else
        *presult = ScaleByReciprocalX(vector, length);
}

static inline QW ScaleVector(QW vector, float scale)
{
    VectorHolder holder = VectorHolderFromFloat(scale);
    return VectorScaleX(vector, holder.m_q);
}

/* the point with weights uA, uB and uC in a triangle */
static inline QW BlendTriangle(float uA, QW a, float uB, QW b, float uC, QW c)
{
    return BlendThreeX(VectorHolderFromFloat(uA).m_q, a, VectorHolderFromFloat(uB).m_q, b, VectorHolderFromFloat(uC).m_q, c);
}

static inline QW RotateVector(QW vector, const MATRIX3Q *protation)
{
    return TransformVector(vector, protation->row[0], protation->row[1], protation->row[2]);
}

/* a vector of the camera's space in the world */
static inline QW RotateVectorByCamera(QW vector, const CM *pcm)
{
    return RotateVector(vector, (const MATRIX3Q *)&pcm->mat);
}

/* Chooses where particle iParticle of cParticle starts, and the direction it faces: a point of the emitter's kind (fixed, in a box, along a
   path, on a mesh) moved along the unit normal by a random distance */
void ChooseEmitoPos(EMITB *pemitb, int iParticle, int cParticle, VECTOR *pposRet, VECTOR *pnormalRet)
{
    EMITO *pemito = (EMITO *)&pemitb->emitok;
    switch (pemito->emitok) {
    case 0:
        *(QW *)pposRet = pemito->pos;
        break;
    case 1: {
        EMITBBOX *pbox = pemito->pbox;
        pposRet->x = GRandInRange(pbox->minX, pbox->maxX);
        pposRet->y = GRandInRange(pbox->minY, pbox->maxY);
        pposRet->z = GRandInRange(pbox->minZ, pbox->maxZ);
        break;
    }
    case 2: {
        CRV *pcrv = (CRV *)pemitb->pinfo->pobj;
        if (pcrv == 0) {
            pposRet->z = 0.0f;
            pposRet->y = 0.0f;
            pposRet->x = 0.0f;
            return;
        }
        float ds = pcrv->as[pcrv->ccv - 1] / cParticle;
        float sMin = iParticle * ds;
        float s = GRandInRange(sMin, sMin + ds);
        switch (pemito->emitnk) {
        default:
            GetPathPosFromS(pcrv, (QW *)pposRet, 0, s);
            break;
        case 2:
            GetPathPosFromS(pcrv, (QW *)pposRet, (QW *)pnormalRet, s);
            goto normalize;
        case 3: {
            VU_SCALE tangent;
            GetPathPosFromS(pcrv, (QW *)pposRet, &tangent.q, s);
            *(QW *)pnormalRet = CrossProduct(tangent.q, pemitb->vec);
            goto normalize;
        }
        }
        break;
    }
    case 3: {
        EMITMESH *pemitmesh = pemito->pemitmesh;
        EMITFACE *pface; /* unset for a mesh with no faces, as in retail */
        float areaLeft = GRandInRange(0.0f, 1.0f) * pemitmesh->area;
        for (int iface = 0; iface < pemitmesh->faceCount; iface++) {
            pface = &pemitmesh->faces[iface];
            areaLeft -= pface->area;
            if (areaLeft <= 0.0f)
                break;
        }
        VU_SCALE posA, posB, posC;
        posA.q = pemitmesh->vertices[pface->vertex[0]];
        posB.q = pemitmesh->vertices[pface->vertex[1]];
        posC.q = pemitmesh->vertices[pface->vertex[2]];
        float uA = GRandInRange(0.0f, 1.0f);
        float uRest = 1.0f - uA;
        float uB = GRandInRange(0.0f, uRest);
        float uC = uRest - uB;
        *(QW *)pposRet = BlendTriangle(uA, posA.q, uB, posB.q, uC, posC.q);
        if (pemito->emitnk == 5) {
            VU_SCALE normalA, normalB, normalC;
            normalA.q = pemitmesh->normals[pface->vertex[0]];
            normalB.q = pemitmesh->normals[pface->vertex[1]];
            normalC.q = pemitmesh->normals[pface->vertex[2]];
            *(QW *)pnormalRet = BlendTriangle(uA, normalA.q, uB, normalB.q, uC, normalC.q);
            goto normalize;
        }
        break;
    }
    }
    switch (pemito->emitnk) {
    case 0:
        *(QW *)pnormalRet = pemito->vec;
        break;
    case 1:
        *(QW *)pnormalRet = VectorSub(*(QW *)pposRet, pemito->vec);
        break;
    case 4: {
        LO *plo = pemitb->pinfo->plo;
        if (plo != 0) {
            MATRIX3Q *pmat = PmatLoWorld(plo);
            *(QW *)pnormalRet = RowDots(pmat->row[0], pmat->row[1], pmat->row[2], RotateVectorByCamera(pemito->vec, &B_002DDF40));
        } else {
            *(QW *)pnormalRet = RotateVectorByCamera(pemito->vec, &B_002DDF40);
        }
        break;
    }
    default:
        *(QW *)pnormalRet = g_2a2da0;
        break;
    }
normalize:
    QW normal;
    NormalizeOrFallback(&normal, *(QW *)pnormalRet, g_2a2da0);
    *(QW *)pnormalRet = normal;
    QW pos = *(QW *)pposRet;
    LM *plmOffset = &pemito->lmOffset;
    *(QW *)pposRet = VectorAdd(pos, ScaleVector(normal, GRandInRange(plmOffset->gMin, plmOffset->gMax)));
}
