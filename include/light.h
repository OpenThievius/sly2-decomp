/* SPDX-License-Identifier: GPL-3.0-or-later */
/* LIGHT, a light object (RebuildLight's argument, ub-light module). Private copy for the typed pass: C++ derives it from LO
   (lo.h); the C sources get the same fields over an opaque 0x50-byte LO prefix. */
#ifndef SLY2_LIGHT_H
#define SLY2_LIGHT_H
#include "sly2.h"
/* LIGHT::mode: a directional light shines along field_0xA0, a point light from its position */
enum LIGHTMODE { LIGHTMODE_Directional = 0, LIGHTMODE_Point = 1 };
#ifdef __cplusplus
#include "lo.h"
#include "xf.h"
#include "bytes12.h"

/* the packet BuildFixedLightPacket builds from an object's lights: where it starts and how many quadwords it has. Readers: RenderGlobsetRtalo, which
   clears 0x30 bytes of it first */
struct LIGHTLIST {
    u8 unknown_0x0[0x14];
    /* 0x14 */ s32 cqwBlocks;
    /* 0x18 */ u32 *pstart;
    u8 unknown_0x1C[0x14];
};

struct LIGHT : LO {
    /* 0x50 */ XF *pxf;                  /* ProjectLightTransform (LIGHT's slot 17, after LO's): reads its generation (XF 0xA4) */
    u8 unknown_0x54[0x4C];
    /* 0xA0 */ QW field_0xA0;            /* BuildObjectLightPacket: the direction a directional light (mode 0) shines in */
    u8 unknown_0xB0[0x30];
    /* 0xE0 */ s32 mode;                 /* RebuildLight (switch), SetLightKind, InvalidateSwLights */
    /* 0xE4 */ s32 generation;           /* ProjectLightTransform raises it to the XF's generation and rebuilds */
    u8 unknown_0xE8[0x8];
    /* 0xF0 */ VECTOR hsv;               /* RebuildLight, SetLightHighlightColor */
    /* 0x100 */ VECTOR pos;              /* RebuildLight (fills it: the light's world position, or zero for a directional one; the one reader) */
    /* 0x110 */ float scaleA;            /* RebuildLight: 1 for a directional light, else the linear fit of rangeA/rangeB, times the larger of strength and hsv.z */
    /* 0x114 */ float scaleB;            /* the same */
    /* 0x118 */ s32 index;               /* the light's slot in SW::aplight: RemoveLightFromSw clears it and stores -1 */
    u8 unknown_0x11C[0x4];
    union {
        /* 0x120 */ s32 block[12];       /* the 0x30-byte block RebuildLight fills (its first word is the mode) and BuildFixedLightPacket copies to the packet */
        struct {                         /* the words of the block RebuildLight names (it fills them: certain) */
            /* 0x120 */ s32 modeCopy;
            /* 0x124 */ float angleA;    /* ConvertAngleStrength's outputs */
            /* 0x128 */ float angleB;    /* stored negated */
            /* 0x12C */ float fitA;      /* FitLinearFunction's outputs (kind 1) */
            /* 0x130 */ float color[3];  /* the light's rgb, divided by the larger of strength and hsv.z */
            /* 0x13C */ float alpha;     /* strength, divided the same way */
            /* 0x140 */ BYTES12 posCopy;  /* the light's position, or the first row of its world matrix (kind 0) */
            /* 0x14C */ float fitB;
        };
    };
    /* 0x150 */ float strength;          /* RebuildLight, SetLightStrength */
    /* 0x154 */ float cone;              /* RebuildLight, SetLightCone */
    /* 0x158 */ s32 field_0x158;         /* InitLight (the constructor, slot 7) sets 1 */
    /* 0x15C */ s32 fExcludeDynamicObjects; /* SetLightFExcludeDynamicObjects; InvalidateSwLights */
    /* 0x160 */ s32 fDynamic;            /* SetLightDynamic; InvalidateSwLights, EnsureSwDefaultLight (finds a light that is not dynamic) */
    /* 0x164 */ float rangeA;            /* RebuildLight; SetLightFallOff copies the pair (rangeA, rangeB) */
    /* 0x168 */ float rangeB;
};
#else
#include "xf.h"
struct LIGHT {
    u8 unknown_0x0[0x50];
    /* 0x50 */ struct XF *pxf;
    u8 unknown_0x54[0x8C];
    /* 0xE0 */ s32 mode;
    /* 0xE4 */ s32 generation;
    u8 unknown_0xE8[0x8];
    /* 0xF0 */ struct VECTOR hsv;
    u8 unknown_0x100[0x50];
    /* 0x150 */ float strength;
    /* 0x154 */ float cone;
};
#endif
#endif
