// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "types.h"
#include "ps2inline.h"
#include "vu0class.h"
#include "alloc.h"
#include "cm.h"
#include "geom.h"
#include "sw.h"
#include "vectorops.h"

#define FACE_FLAG_MARKED 0x4000 // the BSP walk sets it on each face it lists
#define MAX_FACES 0x4000
#define SIGHT_QUAD_CORNERS 4
enum BspWalkResult {
    BSP_WALK_INSIDE = 0,  // the polygon is inside the shape
    BSP_WALK_OUTSIDE = 1,
    BSP_WALK_FACES = 2    // the faces it meets are listed
};

union VU_SCALE { QW q; VECTOR v; };
union PLANE { QW plane; struct { float x, y, z, w; } parts; };
/* a face of a shape (geom.h's GEOMSURF) with the mark the BSP walk sets in its flags */
struct PLN { QW plane; GEOMEDGE *pedge; s32 reserved; s32 grf; s32 pad; };
struct BSP { BSP *pbspNeg; BSP *pbspPos; PLN *ppln; };

/* the beacon over an object of the level (so_wr_22a908.cpp draws it), as this function sees it */
struct BEACON {
    u8 unknown_0x0[0x168];
    /* 0x168 */ void *target;        /* the object it is over */
    u8 unknown_0x16C[0xC];
    /* 0x178 */ s32 heightCameraSerial; /* the camera activation the height was computed for */
    /* 0x17C */ s32 heightValid;
    /* 0x180 */ float height;        /* how far its head is raised so that the camera sees it over what is between them */
};
struct VU_QUAD {
    QW m_q;
    VU_QUAD() __asm__("func_002564C0");
};
class CStackFrame {
public:
    void *m_pvStack;
    CStackFrame();
    ~CStackFrame();
};
extern "C" {
QW PosLoWorld(void *);
void *AllocateBackMemory(ALLOCREQ *);
void bevy_camera_follow_push_out(void *, QW, QW, void *, void *, int *, GEOM ***);
s32 bevy_physics_point_118d08(BSP *, BSP *, s32, QW *, s32 *, PLN ***);
int func_0014F030(void *, void *);
extern SW B_003DD490;
extern QW g_2a2dc0;
extern float D_002C4490;
}
void BuildPlane(PLANE *, QW, QW, QW);
void InitPlaneFromNormalPos(PLANE *, QW, QW);

/* A position raised along the world up */
static inline QW Raised(QW position)
{
    return ScaleAddX(position, g_2a2dc0, VectorHolderFromValue(D_002C4490).m_q);
}

/* The plane through three points */
static inline QW PlaneThrough(QW posA, QW posB, QW posC)
{
    PLANE plane;
    BuildPlane(&plane, posA, posB, posC);
    return plane.plane;
}

/* The corners of the vertical sight quad: the point and the camera, and the same two raised by the scale of D_002C4490 */
static inline void SetSightQuad(QW *corners, const QW &cameraPosition, const QW &position)
{
    corners[0] = position;
    corners[1] = Raised(position);
    corners[2] = Raised(cameraPosition);
    corners[3] = cameraPosition;
}

/* The point at the fraction t from posA to posB */
static inline QW PosBlend(const QW &posA, const QW &posB, float t)
{
    VU_SCALE scale;
    scale.q = VectorFromFloat(1.0f - t);
    QW scaleA = scale.q;
    scale.q = VectorFromFloat(t);
    return BlendX(scaleA, posA, scale.q, posB);
}

/* The world position of the object the beacon is over, or of the beacon itself */
static inline QW BeaconPosition(BEACON *beacon)
{
    if (beacon->target)
        return PosLoWorld(beacon->target);
    return PosLoWorld(beacon);
}

// Works out how far the beacon's head must be raised for the camera to see it, once per camera activation: among the edges that cross the
// vertical quad from the camera to the beacon, the one with the steepest line of sight sets the height.
extern "C" void UpdateBeaconHeight(BEACON *beacon)
{
    if (beacon->heightCameraSerial == B_002DDF40.cplook.cActivate)
        return;
    beacon->heightCameraSerial = B_002DDF40.cplook.cActivate;
    VectorHolder cameraPosition = HolderOf(B_002DDF40.mat.row[3]);
    VectorHolder position = HolderOf(BeaconPosition(beacon));
    beacon->heightValid = 0;
    beacon->height = 0.0f;
    QW corners[SIGHT_QUAD_CORNERS];
    PLANE edgePlanes[SIGHT_QUAD_CORNERS];
    SetSightQuad(corners, cameraPosition.m_q, position.m_q);
    QW plane = PlaneThrough(cameraPosition.m_q, position.m_q, corners[1]);
    for (int corner = 0; corner < SIGHT_QUAD_CORNERS; corner++) {
        QW edge = VectorSub(*(corners + (corner + 1) % SIGHT_QUAD_CORNERS), *(corners + corner));
        VU_QUAD planeCopy;
        planeCopy.m_q = plane;
        QW normal = CrossProduct(edge, planeCopy.m_q);
        normal = ScaleByReciprocalX(normal, SqrtX(SquaredLength(normal)));
        InitPlaneFromNormalPos(&edgePlanes[corner], normal, *(corners + corner));
    }
    CStackFrame frame;
    PLN **faces;
    {
        ALLOCREQ request;
        request.cb = MAX_FACES * sizeof(PLN *);
        request.cbAlign = 0x10;
        faces = (PLN **)AllocateBackMemory(&request);
    }
    int shapeCount;
    GEOM **shapes;
    {
        bevy_camera_follow_push_out(&B_003DD490, VectorMiniXyz(cameraPosition.m_q, position.m_q),
                                    ScaleAddX(VectorMaxXyz(cameraPosition.m_q, position.m_q), g_2a2dc0, VectorHolderFromMemory(D_002C4490).m_q),
                                    (void *)func_0014F030, 0, &shapeCount, &shapes);
    }
    QW delta = VectorSub(position.m_q, cameraPosition.m_q);
    float length = LaneXMoved(SqrtX(SquaredLengthXy(delta)));
    float steepestSlope = LaneZInGeneralRegister(delta) / length;
    float directSlope = steepestSlope;
    for (int shapeIndex = 0; shapeIndex < shapeCount; shapeIndex++) {
        GEOM *shape = shapes[shapeIndex];
        GEOMBSP *tree = &shape->bsp;
        s32 facesLeft = MAX_FACES;
        PLN **facesEnd = faces;
        switch (bevy_physics_point_118d08(tree->absp, tree->absp + tree->cbspBound, SIGHT_QUAD_CORNERS, corners, &facesLeft, &facesEnd)) {
        case BSP_WALK_OUTSIDE:
            continue;
        case BSP_WALK_INSIDE:
            return;
        case BSP_WALK_FACES:
            break;
        }
        int faceCount = facesEnd - faces;
        int faceIndex;
        for (faceIndex = 0; faceIndex < faceCount; faceIndex++) {
            for (GEOMEDGE *edge = faces[faceIndex]->pedge; edge; edge = edge->apedgeNext[0]) {
                PLN *otherFace = (PLN *)shape->shapeWorld.asurf + edge->aisurf[1];
                if (!(otherFace->grf & FACE_FLAG_MARKED))
                    continue;
                VectorHolder posStart = HolderOf(shape->shapeWorld.apos[edge->aipos[0]]);
                VectorHolder posEnd = HolderOf(shape->shapeWorld.apos[edge->aipos[1]]);
                float startDistance = LaneXMoved(PlaneDistance(plane, posStart.m_q));
                float endDistance = LaneXMoved(PlaneDistance(plane, posEnd.m_q));
                if (0.0f < startDistance && 0.0f < endDistance)
                    continue;
                if (startDistance < 0.0f && endDistance < 0.0f)
                    continue;
                float t = startDistance / (startDistance - endDistance);
                QW hitPosition = PosBlend(posStart.m_q, posEnd.m_q, t);
                int inside = 0;
                if (LaneXMoved(PlaneDistance(edgePlanes[0].plane, hitPosition)) < 0.0f &&
                    LaneXMoved(PlaneDistance(edgePlanes[1].plane, hitPosition)) < 0.0f &&
                    LaneXMoved(PlaneDistance(edgePlanes[2].plane, hitPosition)) < 0.0f &&
                    LaneXMoved(PlaneDistance(edgePlanes[3].plane, hitPosition)) < 0.0f)
                    inside = 1;
                if (inside) {
                    delta = VectorSub(hitPosition, cameraPosition.m_q);
                    float hitLength = LaneXMoved(SqrtX(SquaredLengthXy(delta)));
                    float slope = LaneZInGeneralRegister(delta) / hitLength;
                    if (steepestSlope < slope)
                        steepestSlope = slope;
                }
            }
        }
        for (faceIndex = 0; faceIndex < faceCount; faceIndex++)
            faces[faceIndex]->grf &= ~FACE_FLAG_MARKED;
    }
    beacon->heightValid = 1;
    beacon->height = (steepestSlope - directSlope) * LaneXMoved(SqrtX(SquaredLengthXy(VectorSub(cameraPosition.m_q, position.m_q))));
}
