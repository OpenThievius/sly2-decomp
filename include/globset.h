/* SPDX-License-Identifier: GPL-3.0-or-later */
/* GLOBSET, the globset an SO embeds at 0x80 (so.h SO::globset: RenderSoAll, CSo_LoadFromBrx and func_001CD9E0 pass its address).
   GLOBSET::GLOBSET (0x167310, mangled __7GLOBSET) sets the word at 0x4C to -1 and returns its argument; the inlined constructor
   chains of SO-derived classes call it out of line (the factories of new_100008, ConstructGuard, ConstructSly, ConstructMurray,
   NewHbsk). Its real size is not known: the struct below holds the known part only (SO keeps a word of its own at 0xD0 and
   CloneGlobset clears the word at 0x58, which may belong to it), so a view that reaches past it (0x174 of an SO-derived instance)
   pads with unknown_0xOFF arrays after it. C and C++. */
#ifndef SLY2_GLOBSET_H
#define SLY2_GLOBSET_H
#include "types.h"

struct ALO;
struct MATRIX4;
struct GLOBREC;
struct SAA;
struct XF;
struct GEOM;

/* one glob's bound, 0x18 bytes each (GLOBSET::asubglob): LoadGlobsetFromBrx reads it from the stream (the center, then the radius, a
   word and a distance that defaults by the glob's type); MakeGlobBoundHuge resets one to the world center with radius 1e6 */
typedef struct SUBGLOB {
    /* 0x00 */ f32 pos[3];
    /* 0x0C */ f32 radius;
    /* 0x10 */ f32 field_0x10;     /* LoadGlobsetFromBrx: 1e10 or 2000 by the glob's type when the stream holds FLT_MAX */
    /* 0x14 */ u32 field_0x14;     /* LoadGlobsetFromBrx (U32Read) */
} SUBGLOB;

/* the texture matrices a glob takes from a water-ripple object (GLOBENTRY::pviews): RenderGlobsetRtalo sends them after the glob's own */
typedef struct GLOBVIEWS {
    u8 unknown_0x0[0xC];
    /* 0x0C */ void *pwr;          /* the object: its matrices at 0x6F0 and 0x7F0 are the ones UpdateWrMatrixes fills */
    /* 0x10 */ s32 cmat;
    /* 0x14 */ s32 fRelative;      /* send the first set, relative to the glob */
    /* 0x18 */ s32 fPlain;         /* send the second set as it is */
    u8 unknown_0x1C[0x4];
    /* 0x20 */ s32 iqw;            /* the VU address of the first */
} GLOBVIEWS;

#define GLOBENTRY_HIDDEN 0x800 /* GLOBENTRY::grf: ShowHideLoGlob sets it to hide the glob */

/* one glob's state, 0x28 bytes each (GLOBSET::aglobi): PglobiFindSo looks one up by its oid; ShowAloGlob, HideAloGlob
   (ShowHideLoGlob) and HideAloGlobs clear or set flag 0x800 of grf and bit 50 of its geom's word 0x10 (GEOM::grf);
   LoadGlobsetFromBrx fills oid, pxf and that flag (its own view names the bits of grf) */
typedef struct GLOBENTRY {
    /* 0x0 */ s32 oid;             /* LoadGlobsetFromBrx (S32Read), PglobiFindSo, ShowAloGlob compare it */
    /* 0x4 */ struct XF *pxf;      /* LoadGlobsetFromBrx: what the owner's slot 51 (PxfFromRef) returns for the glob's shape id */
    /* 0x8 */ struct MATRIX4 *pmat; /* func_001681F8 multiplies it with the transform's world matrix when it is not null */
    /* 0xC */ s32 grf;             /* flag 0x800: LoadGlobsetFromBrx (from the stream), ShowAloGlob, HideAloGlob, HideAloGlobs; flag 0x1000:
                                      func_001681F8 takes the matrix from the glob's DMA chain; bits 3 to 7: the render pass (RenderGlobsetRtalo) */
    /* 0x10 */ void *pvDma;        /* the glob's DMA chain: CloneGlobset, func_001681F8 */
    /* 0x14 */ s32 field_0x14;     /* CloneGlobset; func_001681F8 sends it as the first word of the glob's packet */
    /* 0x18 */ struct GLOBWEIGHT *aweight; /* the bones, GLOBREC::cweight of them: UploadGlobPoseMatrices (as GLOBINFO), RenderGlobsetRtalo */
    /* 0x1C */ GLOBVIEWS *pviews;  /* RenderGlobsetRtalo */
    /* 0x20 */ struct SAA *psaa;   /* CloneGlobset: the animated texture, cloned with the glob when its flag 4 is set */
    /* 0x24 */ struct GEOM *pgeom; /* ShowAloGlob, HideAloGlob, HideAloGlobs; func_001681F8 and RenderGlobsetRtalo read a world position there */
} GLOBENTRY;

typedef struct GLOBSET {
    /* 0x00 */ struct ALO *palo;   /* its owner: LoadGlobsetFromBrx stores it (and asks it for transforms through SO slot 51), MakeGlobBoundHuge
                                      takes it out of the render tree (RemoveAloFromRenderTree) */
    u8 unknown_0x4[0xC];
    /* 0x10 */ f32 center[3];      /* LoadGlobsetFromBrx (ReadVector), MakeGlobBoundHuge (copies the world center in as a quadword: the word at
                                      0x1C goes with it). Not a VECTOR: that would make GLOBSET 16-aligned, and the factories (factory.h)
                                      embed it at 8-aligned offsets */
    u8 unknown_0x1C[0x4];
    /* 0x20 */ f32 radius;         /* LoadGlobsetFromBrx (F32Read), MakeGlobBoundHuge (1e6) */
    /* 0x24 */ s32 cpsaa;          /* LoadGlobsetFromBrx (U8Read); SetAloScrollingMasterSpeeds, SetAloScrollingOffsets, SetAloEyesClosed and
                                      PsaaFindAlo walk apsaa this far (Sly 1's GLOBSET::cpsaa: source:sly1-decomp include/glob.h,
                                      AGPL-3.0; name only) */
    /* 0x28 */ struct SAA **apsaa; /* LoadGlobsetFromBrx fills it with LoadSaaFromBrx's results (SAA *); the four readers above test each
                                      with FIsBasicDerivedFrom (0x8E, 0x8F: SAA classes) (Sly 1's GLOBSET::apsaa: source:sly1-decomp
                                      include/glob.h, AGPL-3.0; name only) */
    /* 0x2C */ s32 coid;           /* LoadGlobsetFromBrx (U8Read); SetAloSelectedOid: the count of aoid */
    /* 0x30 */ s32 *aoid;          /* LoadGlobsetFromBrx (S32Read each); SetAloSelectedOid looks the oid up in it */
    /* 0x34 */ s32 selected;       /* LoadGlobsetFromBrx and ClearAloSelectedOid set 0; SetAloSelectedOid 0 or -(index in aoid + 3) */
    /* 0x38 */ s32 cglob;          /* LoadGlobsetFromBrx (S16Read; a skipped glob lowers it); PglobiFindSo, ShowAloGlob, HideAloGlob,
                                      HideAloGlobs walk aglobi this far */
    /* 0x3C */ struct GLOBREC *aglob;   /* 0x14 bytes each: LoadGlobsetFromBrx and LoadGlobsetBndTreeFromBrx (its own view calls it asubglobi) */
    /* 0x40 */ GLOBENTRY *aglobi;  /* 0x28 bytes each: the same two (the second's view calls it asubglob), the four above */
    /* 0x44 */ SUBGLOB *asubglob;  /* LoadGlobsetFromBrx allocates it unless the record says there are none; MakeGlobBoundHuge indexes it */
    /* 0x48 */ void *abndnode;     /* LoadGlobsetBndTreeFromBrx; func_001B4478 renders the globset through a node stack when it is set */
    /* 0x4C */ s32 field_0x4C;     /* GLOBSET::GLOBSET and SO_OnPoolClaim (SO's slot 26) set it to -1; func_001CD9E0 calls func_001681F8 on
                                      the globset only while it differs from SW::frame */
#ifdef __cplusplus
    GLOBSET();
#endif
} GLOBSET;

/* GLOBSET::GLOBSET called by its symbol (C callers, ConstructGuard): constructs the globset at pglobset and returns it */
#ifdef __cplusplus
extern "C" GLOBSET *__7GLOBSET(GLOBSET *pglobset);
#else
GLOBSET *__7GLOBSET(GLOBSET *pglobset);
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void MakeGlobBoundHuge(GLOBSET *g, int index);
}
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void func_001681F8(GLOBSET *pglobset);
}
#endif

#endif
