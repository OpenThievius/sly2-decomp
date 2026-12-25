#include "sly2.h"
#include "fbsprite.h"
struct SLOTHEAP;
struct BufferedStream;
struct COLOR4 {
    char component[4];
};
struct ROTATION {
    QW row[3];
};

#define SLOTHEAP_TAG_SPRITE 0x12
#define SLOTHEAP_TAG_SLOT 0x10

extern "C" {
unsigned short ReadBufferedU16(BufferedStream *);
unsigned char ReadBufferedU8(BufferedStream *);
short ReadBufferedS16(BufferedStream *);
unsigned ReadBufferedU32(BufferedStream *);
int ReadBufferedS32(BufferedStream *);
float ReadBufferedFloat(BufferedStream *);
void ReadBufferedRotation3(BufferedStream *, ROTATION *);
void ClearMovieSlot(SLOT *);
void *PvAllocSlotheapClearImpl__FP8SLOTHEAP(SLOTHEAP *, int, int);
}

#define ROTATION_ELEMENT(rotation, row, column) (((float *)&(rotation))[(row) * 4 + (column)])
#define AllocateClear(blot, size, tag) PvAllocSlotheapClearImpl__FP8SLOTHEAP((SLOTHEAP *)(blot)->palloc, size, tag)

// Reads a movie's sprites: the instances with their slots, then the labels with the keys that place, color and clear slots
// and start actions and sounds.
void LoadMovieSprites(BLOT *blot, BufferedStream *stream, BLOT *movie)
{
    movie->csprite = ReadBufferedU16(stream);
    movie->asprite = (sptr)AllocateClear(blot, movie->csprite * sizeof(SPRITE), SLOTHEAP_TAG_SPRITE);
    for (int spriteIndex = 0; spriteIndex < movie->csprite; spriteIndex++) {
        SPRITE *sprite = (SPRITE *)movie->asprite + spriteIndex;
        sprite->fRoot = spriteIndex == 0;
        sprite->pmovie = (SPRITEMOVIE *)movie;
        sprite->cinstance = ReadBufferedU16(stream);
        sprite->insts = (SPRITEINST *)AllocateClear(blot, sprite->cinstance * sizeof(SPRITEINST), SLOTHEAP_TAG_SPRITE);
        int slotCount = ReadBufferedU16(stream);
        for (int instanceIndex = 0; instanceIndex < sprite->cinstance; instanceIndex++) {
            SPRITEINST *instance = sprite->insts + instanceIndex;
            instance->t = 0.0f;
            instance->ilabel = -1;
            instance->ikeyNext = 0;
            instance->fPaused = 0;
            instance->cslot = slotCount;
            instance->aslot = (SLOT *)AllocateClear(blot, slotCount * sizeof(SLOT), SLOTHEAP_TAG_SLOT);
            for (int slotIndex = 0; slotIndex < instance->cslot; slotIndex++)
                ClearMovieSlot(instance->aslot + slotIndex);
        }
        sprite->clabel = ReadBufferedU16(stream);
        sprite->labels = (SPRITELABEL *)AllocateClear(blot, sprite->clabel * sizeof(SPRITELABEL), SLOTHEAP_TAG_SPRITE);
        sprite->ilabelPending = -1;
        for (int labelIndex = 0; labelIndex < sprite->clabel; labelIndex++) {
            SPRITELABEL *label = sprite->labels + labelIndex;
            label->pblot = movie;
            label->psprite = sprite;
            label->dt = ReadBufferedFloat(stream);
            label->id = ReadBufferedS32(stream);
            label->ckey = ReadBufferedU16(stream);
            label->akey = (SPRITEKEY *)AllocateClear(blot, label->ckey * sizeof(SPRITEKEY), SLOTHEAP_TAG_SPRITE);
            for (int keyIndex = 0; keyIndex < label->ckey; keyIndex++) {
                SPRITEKEY *key = label->akey + keyIndex;
                key->t = ReadBufferedFloat(stream);
                key->cplace = ReadBufferedU8(stream);
                key->aplace = (SPRITEPLACE *)AllocateClear(blot, key->cplace * sizeof(SPRITEPLACE), SLOTHEAP_TAG_SPRITE);
                for (int placeIndex = 0; placeIndex < key->cplace; placeIndex++) {
                    SPRITEPLACE *place = key->aplace + placeIndex;
                    place->idChar = ReadBufferedU16(stream);
                    place->islot = ReadBufferedU16(stream);
                    place->cmask = ReadBufferedU16(stream);
                    place->icolor = ReadBufferedS16(stream);
                    place->fTween = ReadBufferedU8(stream);
                    place->flag = ReadBufferedU8(stream);
                    place->idDepth = ReadBufferedS32(stream);
                    ROTATION rotation;
                    ReadBufferedRotation3(stream, &rotation);
                    ROTATION placement = rotation;
                    float *transform = &place->xf.a;
                    transform[0] = ROTATION_ELEMENT(placement, 0, 0);
                    transform[1] = ROTATION_ELEMENT(placement, 0, 1);
                    transform[2] = ROTATION_ELEMENT(placement, 1, 0);
                    transform[3] = ROTATION_ELEMENT(placement, 1, 1);
                    transform[4] = ROTATION_ELEMENT(placement, 2, 0);
                    transform[5] = ROTATION_ELEMENT(placement, 2, 1);
                }
                key->cpair = ReadBufferedU8(stream);
                key->apair = (SPRITEPAIR *)AllocateClear(blot, key->cpair * sizeof(SPRITEPAIR), SLOTHEAP_TAG_SPRITE);
                for (int pairIndex = 0; pairIndex < key->cpair; pairIndex++) {
                    SPRITEPAIR *pair = key->apair + pairIndex;
                    COLOR4 add, mul;
                    *(unsigned *)&add = ReadBufferedU32(stream);
                    *(unsigned *)&mul = ReadBufferedU32(stream);
                    *(COLOR4 *)&pair->add = add;
                    *(COLOR4 *)&pair->mul = mul;
                }
                key->cclear = ReadBufferedU8(stream);
                key->aclear = (u16 *)AllocateClear(blot, key->cclear * sizeof(u16), SLOTHEAP_TAG_SPRITE);
                for (int clearIndex = 0; clearIndex < key->cclear; clearIndex++)
                {
                    unsigned short *clearedSlot = key->aclear + clearIndex;
                    *clearedSlot = ReadBufferedU16(stream);
                }
                key->caction = ReadBufferedU8(stream);
                key->aaction = (u8 *)AllocateClear(blot, key->caction, SLOTHEAP_TAG_SPRITE);
                for (int actionIndex = 0; actionIndex < key->caction; actionIndex++)
                    key->aaction[actionIndex] = ReadBufferedU8(stream);
                key->cactionRec = ReadBufferedU8(stream);
                key->aactionRec = (SPRITEACTION *)AllocateClear(blot, key->cactionRec * sizeof(SPRITEACTION), SLOTHEAP_TAG_SPRITE);
                for (int soundIndex = 0; soundIndex < key->cactionRec; soundIndex++) {
                    key->aactionRec[soundIndex].kind = ReadBufferedU8(stream);
                    if ((u32)key->aactionRec[soundIndex].kind < 2)
                        key->aactionRec[soundIndex].arg = ReadBufferedS32(stream);
                    else
                        key->aactionRec[soundIndex].arg = ReadBufferedS32(stream);
                }
            }
        }
    }
}
