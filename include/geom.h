/* SPDX-License-Identifier: GPL-3.0-or-later */
/* GEOM, one 0xB0-byte element of SO::ageom (include/so.h, which only forward-declares it): a collision shape bound to the XF it
   follows. Other sources still declare their own views of the same elements (ProjectSoTransform, FFilterOxa, GetBombVictims). C and C++. */
#ifndef SLY2_GEOM_H
#define SLY2_GEOM_H
#include "xf.h"
#ifdef __cplusplus
#include "vec.h"
#endif

struct BSP;
struct GEOMEDGE;

/* a face of a shape (0x20 bytes): its normal (EnsureSogeomLvo, FCheckJtSingleEdge), then the first edge of the list that has it as the edge's
   first face and of the one that has it as the second (FCheckJtEdgeGrab) */
struct GEOMSURF {
    /* 0x00 */ QW normal;
    /* 0x10 */ struct GEOMEDGE *apedgeFirst[2];
    /* 0x18 */ s32 grf; /* marks set while a search walks the faces: bevy_physics_point_118d08 (0x4000), AddVehicleWheelBspXps (0x400, 0x800) */
    /* 0x1C */ s32 ipos; /* one of its vertices: CloneGeom and TransformGeom put the moved plane through it */
#ifdef __cplusplus
    VEC Plane() const { return normal; } /* the plane: the normal, its distance in w (MarkSoContactsBspBsp) */
#endif
};

/* an edge of a shape (0x10 bytes): the two vertices it joins, the two faces it separates (EnsureSogeomLvo) and the next edge of each face's list
   (FCheckJtEdgeGrab) */
struct GEOMEDGE {
    /* 0x0 */ u16 aipos[2];
    /* 0x4 */ u16 aisurf[2];
    /* 0x8 */ struct GEOMEDGE *apedgeNext[2];
};

/* the vertices, faces and edges of a shape in one space (EnsureSogeomLvo) */
struct GEOMSHAPE {
    /* 0x00 */ s32 cpos;
    /* 0x04 */ QW *apos;
    /* 0x08 */ s32 csurf;
    /* 0x0C */ struct GEOMSURF *asurf;
    /* 0x10 */ s32 cedge;
    /* 0x14 */ struct GEOMEDGE *aedge;
};

/* three vertices of a face, in the winding of its normal (EnsureSogeomLvo) */
struct GEOMTRI {
    s32 aipos[3];
};

/* what EnsureSogeomLvo allocates once per shape: two vectors for each vertex and a triangle for each face */
struct GEOMLVO {
    /* 0x0 */ struct VECTOR *avel;    /* the velocity of each vertex: UpdateStepPhys; SetStepHullPart clears it */
    /* 0x4 */ struct VECTOR *field_0x4;      /* one per vertex too: IntegrateCloth adds it to the velocity as an acceleration */
    /* 0x8 */ struct GEOMTRI *atri;
};

/* a shape's BSP tree (ReadFaceTree fills it) */
struct GEOMBSP {
    /* 0x0 */ s32 cbsp;
    /* 0x4 */ s32 field_0x4;
    /* 0x8 */ s32 cbspBound;          /* SquishCmEye: the nodes from this one on are not searched */
    /* 0xC */ struct BSP *absp;
};

/* GEOM::grf: the shape is the sphere of its radius about its transform, not a BSP */
#define GEOM_SPHERE (1ULL << 49)
/* GEOM::grf: hidden with its glob (ShowHideLoGlob) */
#define GEOM_HIDDEN (1ULL << 50)

struct GEOM {
    /* 0x00 */ struct XF *pxf;          /* the transform the shape follows: CacheSoGeomWorlds, UpdateGeomShapeWorld */
    /* 0x04 */ struct SO *pso;          /* its owner: UpdateGeomShapeWorld passes it to MarkSoOxaDirty; GetBombVictims reads it too */
    /* 0x8 */ f32 radius;              /* CloneCloth sets it to the largest vertex length; CSo_LoadFromBrx reads a float into it */
    /* 0xC */ s32 alo;                  /* PpartFindAlo compares it with the id it is given; EnableAloPart, DisableAloPart match it with their argument */
#ifdef __cplusplus
    union {
        /* 0x10 */ u64 grf;             /* CacheSoGeomWorlds tests bit 50; FFilterOxa and ProjectSoTransform read the same word */
        /* 0x10 */ s16 ashGrf[4];       /* the same word in halves: SetSoImpactKind and AbsorbSoContactWkrs read the damage dealt at 0x14 (ashGrf[2], a short) */
        /* 0x10 */ struct GEOMLVO *plvo; /* the low word: EnsureSogeomLvo allocates it, UpdateStepPhys and SetStepHullPart write through it */
        struct {
            u8 unknown_0x10[0x4];
            /* 0x14 */ s16 damage;      /* ashGrf[2] by name */
            u64 fBit48 : 1;             /* CSo_LoadFromBrx reads them one byte each */
            u64 fSphere : 1;            /* bit 49, GEOM_SPHERE */
            u64 fHidden : 1;            /* bit 50 */
        } loadBits;
    };
#else
    /* 0x10 */ u64 grf;
#endif
    /* 0x18 */ s32 grftak;              /* the take flags the shape answers to: AbsorbSoContactWkrs passes them to PaloFindWkrAbsorber, SetSoImpactKind swaps them
                                           between two values, SetAloPartGrftak sets them on the shapes whose alo it is given */
    /* 0x1C */ s32 cfixed;             /* CloneCloth copies it and splits the vertex block at it; CSo_LoadFromBrx reads a short into it */
    /* 0x20 */ struct MATRIX4 matWorld; /* CacheSoGeomWorlds copies the XF's world matrix here */
    /* 0x60 */ struct GEOM *pgeomNext; /* the link of its object's OXA::dlGeom (PoxaAllocSw: InitDl ibDle 0x60; AddSoGeomToOxa appends): IntersectSwBoundingSphere
                                          and bevy_camera_follow_push_out walk it */
#ifndef __mips__
    struct GEOM *pgeomPrev;         /* host only: the DLE's prev word (retail's is unknown_0x64); a host's link is two wide pointers */
#endif
    u8 unknown_0x64[0x4];
#ifdef __cplusplus
    union {
        /* 0x68 */ struct GEOMBSP bsp;
        /* 0x68 */ u8 field_0x68[0x10]; /* CloneCloth hands both blocks to CloneBspc as the tree (0x68) and its planes (0x90); CSo_LoadFromBrx passes 0x68 to ReadBspc */
    };
    union {
        /* 0x78 */ struct GEOMSHAPE shapeLocal; /* the shape in its own space */
        /* 0x78 */ u8 field_0x78[0x18]; /* UpdateGeomShapeWorld passes both blocks to TransformGeom with the XF's world matrix */
    };
    union {
        /* 0x90 */ struct GEOMSHAPE shapeWorld; /* the shape in the world */
        /* 0x90 */ u8 field_0x90[0x18];
    };
#else
    /* 0x68 */ u8 field_0x68[0x10];
    /* 0x78 */ u8 field_0x78[0x18];
    /* 0x90 */ u8 field_0x90[0x18];
#endif
    /* 0xA8 */ s32 generationBound;     /* UpdateGeomShapeWorld: the XF generation the two blocks were computed for */
    /* 0xAC */ s32 generationMat;       /* CacheSoGeomWorlds: the XF generation matWorld was copied at */
#ifdef __cplusplus
    VEC WorldPosition(int ipos) const { return shapeWorld.apos[ipos]; } /* a vertex in the world: MarkSoContactsBspBsp */
    VEC WorldCenter() const { return pxf->matWorld.row[3]; }            /* where the transform it follows puts its origin: the same */
#endif
};

#if defined(__mips__)
typedef char check_GEOM_size[(sizeof(struct GEOM) == 0xB0) ? 1 : -1];
typedef char check_GEOMSURF_size[(sizeof(struct GEOMSURF) == 0x20) ? 1 : -1];
typedef char check_GEOMEDGE_size[(sizeof(struct GEOMEDGE) == 0x10) ? 1 : -1];
typedef char check_GEOMSHAPE_size[(sizeof(struct GEOMSHAPE) == 0x18) ? 1 : -1];
typedef char check_GEOMTRI_size[(sizeof(struct GEOMTRI) == 0xC) ? 1 : -1];
typedef char check_GEOM_pgeomNext[((unsigned int)&((struct GEOM *)0)->pgeomNext == 0x60) ? 1 : -1];
typedef char check_GEOM_matWorld[((unsigned int)&((struct GEOM *)0)->matWorld == 0x20) ? 1 : -1];
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
struct MATRIX4;

extern "C" {
void CloneGeom(GEOMSHAPE *source, MATRIX4 *transform, GEOMSHAPE *clone);
int ReadBufferedQuadratic(void *stream, void *destination);
int ReadBufferedRange(void *stream, void *destination);
void SkipBufferedBlock(void *stream);
}
#endif

#endif
