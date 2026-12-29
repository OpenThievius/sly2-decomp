#include "sly2.h"
#include "fbsprite.h"
#include "bis.h"
struct SLOTHEAP;
#define SLOTHEAP_TAG_SPRITE 0x12
#define SLOTHEAP_TAG_SLOT 0x10

extern "C" {
void ClearMovieSlot(SLOT *);
void *PvAllocSlotheapClearImpl__FP8SLOTHEAP(SLOTHEAP *, int, int);
}

#define AllocateClear(blot, size, tag) PvAllocSlotheapClearImpl__FP8SLOTHEAP((SLOTHEAP *)(blot)->palloc, size, tag)

// Reads a movie's sprites: the instances with their slots, then the labels with the keys that place, color and clear slots
// and start actions and sounds.
extern "C" void LoadMovieSprites(BLOT *blot, BufferedStream *stream, BLOT *movie)
{
    movie->csprite = stream->ReadU16();
    movie->asprite = (sptr)AllocateClear(blot, movie->csprite * sizeof(SPRITE), SLOTHEAP_TAG_SPRITE);
    for (int spriteIndex = 0; spriteIndex < movie->csprite; spriteIndex++) {
        SPRITE *sprite = (SPRITE *)movie->asprite + spriteIndex;
        sprite->fRoot = spriteIndex == 0;
        sprite->pmovie = (SPRITEMOVIE *)movie;
        sprite->cinstance = stream->ReadU16();
        sprite->insts = (SPRITEINST *)AllocateClear(blot, sprite->cinstance * sizeof(SPRITEINST), SLOTHEAP_TAG_SPRITE);
        int slotCount = stream->ReadU16();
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
        sprite->clabel = stream->ReadU16();
        sprite->labels = (SPRITELABEL *)AllocateClear(blot, sprite->clabel * sizeof(SPRITELABEL), SLOTHEAP_TAG_SPRITE);
        sprite->ilabelPending = -1;
        for (int labelIndex = 0; labelIndex < sprite->clabel; labelIndex++) {
            SPRITELABEL *label = sprite->labels + labelIndex;
            label->pblot = movie;
            label->psprite = sprite;
            label->dt = stream->ReadFloat();
            label->id = stream->ReadS32();
            label->ckey = stream->ReadU16();
            label->akey = (SPRITEKEY *)AllocateClear(blot, label->ckey * sizeof(SPRITEKEY), SLOTHEAP_TAG_SPRITE);
            for (int keyIndex = 0; keyIndex < label->ckey; keyIndex++) {
                SPRITEKEY *key = label->akey + keyIndex;
                key->t = stream->ReadFloat();
                key->cplace = stream->ReadU8();
                key->aplace = (SPRITEPLACE *)AllocateClear(blot, key->cplace * sizeof(SPRITEPLACE), SLOTHEAP_TAG_SPRITE);
                for (int placeIndex = 0; placeIndex < key->cplace; placeIndex++) {
                    SPRITEPLACE *place = key->aplace + placeIndex;
                    place->idChar = stream->ReadU16();
                    place->islot = stream->ReadU16();
                    place->cmask = stream->ReadU16();
                    place->icolor = stream->ReadS16();
                    place->fTween = stream->ReadU8();
                    place->flag = stream->ReadU8();
                    place->idDepth = stream->ReadS32();
                    SPRITEROTATION rotation;
                    ReadBufferedRotation3(stream, (MATRIX3 *)&rotation);
                    StoreAffine(&place->xf.a, rotation);
                }
                key->cpair = stream->ReadU8();
                key->apair = (SPRITEPAIR *)AllocateClear(blot, key->cpair * sizeof(SPRITEPAIR), SLOTHEAP_TAG_SPRITE);
                for (int pairIndex = 0; pairIndex < key->cpair; pairIndex++) {
                    SPRITEPAIR *pair = key->apair + pairIndex;
                    RGBA add, mul;
                    *(unsigned *)&add = stream->ReadU32();
                    *(unsigned *)&mul = stream->ReadU32();
                    pair->add = add;
                    pair->mul = mul;
                }
                key->cclear = stream->ReadU8();
                key->aclear = (u16 *)AllocateClear(blot, key->cclear * sizeof(u16), SLOTHEAP_TAG_SPRITE);
                for (int clearIndex = 0; clearIndex < key->cclear; clearIndex++)
                {
                    unsigned short *clearedSlot = key->aclear + clearIndex;
                    *clearedSlot = stream->ReadU16();
                }
                key->caction = stream->ReadU8();
                key->aaction = (u8 *)AllocateClear(blot, key->caction, SLOTHEAP_TAG_SPRITE);
                for (int actionIndex = 0; actionIndex < key->caction; actionIndex++)
                    key->aaction[actionIndex] = stream->ReadU8();
                key->cactionRec = stream->ReadU8();
                key->aactionRec = (SPRITEACTION *)AllocateClear(blot, key->cactionRec * sizeof(SPRITEACTION), SLOTHEAP_TAG_SPRITE);
                for (int recordIndex = 0; recordIndex < key->cactionRec; recordIndex++) {
                    key->aactionRec[recordIndex].kind = stream->ReadU8();
                    // Every kind's argument is read alike.
                    if ((u32)key->aactionRec[recordIndex].kind < 2)
                        key->aactionRec[recordIndex].arg = stream->ReadS32();
                    else
                        key->aactionRec[recordIndex].arg = stream->ReadS32();
                }
            }
        }
    }
}
