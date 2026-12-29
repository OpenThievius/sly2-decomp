/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The movie sprites of src/font-break/ (Place/Start/Stop/Seek/Update/RefreshSpriteInstance, PlayRootSpriteLabel*, QueueSpriteInstanceSlots).
   SPRITE is the 0x30-byte record blotsprite.h calls BLOTSPRITE (clabel, cinstance, label list, instance list, transform): the same
   layout, with the fields these functions read added (stamp and stopped state at 0x10 to 0x20, the owning movie at 0x24, the root flag
   at 0x28, the transform typed as a 2D affine). SPRITELABEL (0x18 bytes) holds a label's keys, length, sprite and id, SPRITEINST
   (0x18 bytes) one playing instance, SLOT (0x70 bytes) one character slot of an instance. C++ only. */
#ifndef FBSPRITE_H
#define FBSPRITE_H
#include "types.h"
#include "rgba.h"
#include "blot.h"
#include "rogwindow.h"

struct AMB;
struct SPRITE;

/* the instance's ambient sound is held through a reference pointer (StopSpriteInstance clears it with VirtualRefPtr_Assign); reading it
   goes through the conversion operator */
extern "C" void VirtualRefPtr_Assign(AMB **, AMB *);

struct AMBREF {
    AMB *pamb;
    operator AMB *() const { return pamb; }
    void operator=(AMB *pambNew) { VirtualRefPtr_Assign(&pamb, pambNew); }
};

extern "C" void StopAmb(AMB *, float);

/* stops the sound at once and clears the reference */
static inline void StopAmbRef(AMB **ppamb)
{
    if (ppamb != 0 && *ppamb != 0) {
        StopAmb(*ppamb, 0.0f);
        VirtualRefPtr_Assign(ppamb, 0);
    }
}

/* a 2D affine transform (a, b, c, d: the 2x2 part; e, f: the translation), padded to a quadword */
struct AFFINE2D {
    f32 a, b, c, d, e, f;
    f32 unknown_0x18;
    f32 unknown_0x1C;
} __attribute__((aligned(16)));

/* A placement and a colour pair read by LoadMovieSprites. */
struct SPRITEPLACE {
    u16 idChar, islot, cmask;
    s16 icolor;
    u8 unknown_0x8[8];
    AFFINE2D xf;
    u8 fTween, flag;
    u8 unknown_0x32[2];
    s32 idDepth;
    u8 unknown_0x38[8];
};
struct SPRITEPAIR { RGBA mul, add; };
#if defined(__mips__)
typedef char check_SPRITEPLACE_size[(sizeof(SPRITEPLACE) == 0x40) ? 1 : -1];
typedef char check_SPRITEPLACE_xf[((unsigned int)&((SPRITEPLACE *)0)->xf == 0x10) ? 1 : -1];
typedef char check_SPRITEPAIR_size[(sizeof(SPRITEPAIR) == 8) ? 1 : -1];
#endif

/* one sound action of a key (SPRITEKEY::aactionRec): LoadMovieSprites reads the pair, ApplySpriteKeySounds carries it out */
struct SPRITEACTION {
    /* 0x0 */ s32 kind;             /* 0 starts the instance's ambient, 1 stops it, 2 starts the stream, 3 stops it */
    /* 0x4 */ s32 arg;              /* what a start plays; LoadMovieSprites reads it for kinds 0, 1 and above */
};

/* one key of a label: its actions (ApplySpriteKeyActions pauses the instance on action 7) */
struct SPRITEKEY {
    /* 0x00 */ f32 t;               /* the key's time: AdvanceSpriteInstance, LoadMovieSprites (UpdateSpriteInstance reads it through its own view) */
    /* 0x04 */ u8 cplace;           /* LoadMovieSprites (the loader that fills the key): the counts of the lists a key holds */
    /* 0x05 */ u8 cpair;
    /* 0x06 */ u8 cclear;           /* the slots the key clears: ClearSpriteKeySlots, LoadMovieSprites (two readers agree) */
    /* 0x07 */ u8 caction;
    /* 0x08 */ u8 *aaction;
    /* 0x0C */ struct SPRITEPLACE *aplace; /* LoadMovieSprites: cplace 0x40-byte places */
    /* 0x10 */ struct SPRITEPAIR *apair; /* LoadMovieSprites: cpair 8-byte pairs */
    /* 0x14 */ u16 *aclear;         /* the indices of the slots it clears: ClearSpriteKeySlots, LoadMovieSprites (cclear halfwords) */
    /* 0x18 */ u8 cactionRec;       /* LoadMovieSprites: the number of 8-byte {kind, argument} records at aactionRec */
    u8 unknown_0x19[3];
    /* 0x1C */ SPRITEACTION *aactionRec;
};

/* a 64-bit clock value (g_2ddf18); kept in a struct because StopSpriteInstance copies it as a struct */
struct SPRITESTAMP {
    u64 value;
};

struct SPRITELABEL {
    /* 0x00 */ u16 ckey;            /* the number of keys in akey: AdvanceSpriteInstance, LoadMovieSprites */
    u8 unknown_0x2[2];
    /* 0x04 */ SPRITEKEY *akey;     /* reader: ApplySpriteKeyActions */
    /* 0x08 */ f32 dt;              /* the label's length: SeekSpriteInstanceFraction, SeekSpriteInstanceTime, UpdateSpriteInstance */
    /* 0x0C */ BLOT *pblot;         /* QueueSpriteInstanceSlots queues onto its list (sl, 0xFC) */
    /* 0x10 */ struct SPRITE *psprite; /* RefreshSpriteInstance, ApplySpriteKeyActions */
    /* 0x14 */ s32 id;              /* PlayRootSpriteLabel, PlaceSpriteInstance */
};

/* a movie character (the dictionary of LoadMovieDictionary keeps them 0x40 bytes apart); a slot's pchar points at one. Readers of the fields:
   type: FindSpriteTransform, RestartSpriteOnLabel, PlaceMovieCharacter, RemoveMovieCharacter, QueueMovieCharacter (DrawMovieCharacter and
   UpdateMovieCharacter read it as `kind`); pblot: PlaceMovieCharacter, RemoveMovieCharacter, QueueMovieCharacter; id: an object id for type 6; pwindow: PlaceMovieCharacter sets it (RtAlo_Show's window), RemoveMovieCharacter reads its pcamobj and clears it. */
struct MOVIECHAR {
    s32 idChar;
    /* 0x04 */ s32 type;            /* 4: a sprite, 6: a rog-path object, 1, 3, 7: drawn through the slot's list */
    /* 0x08 */ BLOT *pblot;
    u8 unknown_0xC[4];
    /* 0x10 */ s32 id;
    /* 0x14 */ ROGWINDOW *pwindow;
    u8 unknown_0x18[0x28];
};

/* MOVIECHAR::type */
enum MovieCharacterKind {
    MOVIE_CHARACTER_SHAPE = 1,
    MOVIE_CHARACTER_TEXT = 3,
    MOVIE_CHARACTER_SPRITE = 4,
    MOVIE_CHARACTER_WINDOW = 6,     /* what a window's camera sees */
    MOVIE_CHARACTER_BITMAP = 7,
    MOVIE_CHARACTER_FONT = 8
};

#define MOVIE_CHARACTER_BYTES 0x40   /* from one character of a dictionary to the next */
#define ROOT_SPRITE_LABEL 0x314      /* the label that stands for the blot's root sprite */
#define NEUTRAL_ADD 0x7F7F7F7F       /* a slot color that adds nothing: 0x7F is the zero of each byte */
#define NEUTRAL_MUL 0xFFFFFFFF       /* a slot color that leaves the color as it is */

/* two quadword-aligned temporaries, each a transform or a pair of colours */
struct SCRATCH {
    union { AFFINE2D xf; struct { RGBA rgba0; u8 unknown_0x4[12]; RGBA rgba1; u8 unknown_0x14[12]; } colors; } first;
    union { AFFINE2D xf; struct { RGBA rgba0; u8 unknown_0x4[12]; RGBA rgba1; } colors; } second;
};

/* one character slot of an instance (RefreshSpriteInstance fills the current transform and colours) */
struct SLOT {
    /* 0x00 */ RGBA rgbaAdd;
    /* 0x04 */ RGBA rgbaMul;
    u8 unknown_0x8[8];
    /* 0x10 */ AFFINE2D xf;
    /* 0x30 */ MOVIECHAR *pchar;
    /* 0x34 */ s32 maskMode;
    /* 0x38 */ f32 tFrom;
    /* 0x3C */ RGBA rgbaAddFrom;
    /* 0x40 */ RGBA rgbaMulFrom;
    /* 0x44 */ AFFINE2D *pxfFrom;
    /* 0x48 */ f32 tTo;
    /* 0x4C */ RGBA rgbaAddTo;
    /* 0x50 */ RGBA rgbaMulTo;
    /* 0x54 */ AFFINE2D *pxfTo;
    /* 0x58 */ s32 iinst;
    /* 0x5C */ f32 tUpdated;
    /* 0x60 */ u8 fTween;
    /* 0x61 */ u8 flag;                 /* readers: QueueMovieCharacter sets it from QueueSpriteInstanceSlots' third word, DrawBlotMovie passes it to DrawMovieCharacter */
    u8 unknown_0x62[2];
    /* 0x64 */ s32 idDepth;          /* readers: RestartSpriteAtDepthOnLabel */
    /* 0x68 */ void *pslNext;
    u8 unknown_0x6C[4];
};

struct SPRITEINST {
    /* 0x00 */ s32 cslot;
    /* 0x04 */ SLOT *aslot;
    /* 0x08 */ s16 ilabel;          /* -1 when unused */
    /* 0x0A */ s16 ikeyNext;
    /* 0x0C */ f32 t;              /* LoadMovieSprites clears it */
    /* 0x10 */ s32 fPaused;
    /* 0x14 */ AMBREF ramb;
};

/* the movie a sprite belongs to, as a flat view of the BLOT (blot.h): asprite at 0x84, the world object and the transform at 0xF4 */
struct SPRITEMOVIE {
    u8 unknown_0x0[0x84];
    /* 0x84 */ struct SPRITE *asprite;
    u8 unknown_0x88[0x6C];
    /* 0xF4 */ void *plo;
    /* 0xF8 */ AFFINE2D *pxf;
};

struct SPRITE {
    /* 0x00 */ u16 clabel;
    /* 0x02 */ u16 cinstance;           /* readers: PlayBlotSpriteLabel, LoadMovieSprites (blotsprite.h's cinstance) */
    /* 0x04 */ SPRITELABEL *labels;
    /* 0x08 */ SPRITEINST *insts;
    u8 unknown_0xC[4];
    /* 0x10 */ SPRITESTAMP stamp;           /* g_2ddf18 when StopSpriteInstance saved the stopped state below */
    /* 0x18 */ f32 tStopped;
    /* 0x1C */ s32 ilabelStopped;
    /* 0x20 */ s32 ilabelPending;
    /* 0x24 */ SPRITEMOVIE *pmovie;
    /* 0x28 */ s32 fRoot;
    /* 0x2C */ AFFINE2D *pxf;
};

#ifdef __cplusplus
/* a movie's rotation as the stream gives it; its 2D affine part is the first two columns of the three rows */
struct SPRITEROTATION {
    float mat[3][4];
} __attribute__((aligned(16)));

static inline void StoreAffine(float *affine, SPRITEROTATION rotation)
{
    affine[0] = rotation.mat[0][0];
    affine[1] = rotation.mat[0][1];
    affine[2] = rotation.mat[1][0];
    affine[3] = rotation.mat[1][1];
    affine[4] = rotation.mat[2][0];
    affine[5] = rotation.mat[2][1];
}

static inline SPRITELABEL *LabelFromIndex(SPRITE *sprite, int index) { return &sprite->labels[index]; }

static inline int IsSpritePlaying(SPRITE *sprite)
{
    int playing = 0;
    for (int instanceIndex = 0; instanceIndex < sprite->cinstance; instanceIndex++) {
        if (sprite->insts[instanceIndex].ilabel != -1)
            playing = 1;
    }
    return playing;
}

static inline float GClamp(float value, float low, float high)
{
    float lowered = low < value ? value : low;
    return lowered < high ? lowered : high;
}

/* child's transform followed by parent's */
static inline AFFINE2D Mult(const AFFINE2D &child, const AFFINE2D &parent)
{
    AFFINE2D product;
    float ca = child.a, cb = child.b, cc = child.c, cd = child.d, ce = child.e, cf = child.f;
    product.a = ca * parent.a + cb * parent.c;
    product.b = ca * parent.b + cb * parent.d;
    product.c = cc * parent.a + cd * parent.c;
    product.d = cc * parent.b + cd * parent.d;
    product.e = ce * parent.a + cf * parent.c + parent.e;
    product.f = ce * parent.b + cf * parent.d + parent.f;
    return product;
}
/* Functions that several sources call. */
struct RGBA;

extern "C" {
void ClearSpriteInstance(SPRITE *psprite, int iinst);
void RemoveMovieCharacter(MOVIECHAR* character, SLOT* slot);
void StopSpriteInstance(SPRITE *psprite, int iinst);
void UpdateMovieCharacter(MOVIECHAR *character, SLOT *slot, float dt, AFFINE2D *transform, RGBA *addColor, RGBA *mulColor);
}
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
int IinstFindFreeSprite(SPRITE *psprite);
void StopRootSprite(SPRITE *sprite);
void func_002185F8(SPRITE *sprite, s32 iinst, s32 fFade);
}
#endif

#endif
