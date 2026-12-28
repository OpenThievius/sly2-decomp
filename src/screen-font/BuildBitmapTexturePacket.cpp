#include "sly2.h"
#include "gifs.h"
#include "shdframes.h"
#include "stackframe.h"
#include "blot.h"
#include "fbsprite.h"
struct BITMAPCHARACTER {
    u8 unknown_0x0[0x4];
    /* 0x04 */ int kind;
    u8 unknown_0x8[0x8];
    /* 0x10 */ int shaderId;
    u8 unknown_0x14[0x8];
    /* 0x1C */ int packetSize;
    /* 0x20 */ int packet;
};

#define TEXTURE_PACKET_QUADWORDS 0x10
#define GIF_REG_AD 0xE // the GIF tag's descriptor of a register write
#define TEX1_LINEAR 0x60
#define CLAMP_BOTH 5

enum GsRegister {
    GS_TEX0_1 = 0x06,
    GS_CLAMP_1 = 0x08,
    GS_TEX1_1 = 0x14
};

extern "C" SHDFRAMES *PshdframesFromOid(int);
struct DMAS;
extern "C" void AllocateTempPacketBuffer(DMAS *dmas, int quadwordCount);
extern "C" void AddPrimPack__4GIFSiiUl(GIFS *, int, int, u64);
extern "C" void PackAD__4GIFSll(GIFS *, s64, s64);
extern "C" void EndGifPacket(GIFS *);
extern "C" void DMAS_DetachCopy(GIFS *, void *, int *, int, int *);

// Builds the packet that sets a bitmap character's texture, the first frame of its shader.
extern "C" void BuildBitmapTexturePacket(BLOT *blot, BITMAPCHARACTER *character)
{
    CSTACKFRAME stackFrame;
    CStackFrame_Construct(&stackFrame);
    if (character->kind == MOVIE_CHARACTER_BITMAP) {
        character->packetSize = 0;
        character->packet = 0;
        SHDFRAMES *frames = PshdframesFromOid(character->shaderId);
        if (frames != 0) {
            GIFS gifs;
            AllocateTempPacketBuffer(&gifs, TEXTURE_PACKET_QUADWORDS);
            AddPrimPack__4GIFSiiUl(&gifs, 0, 1, GIF_REG_AD);
            PackAD__4GIFSll(&gifs, GS_TEX0_1, *frames->aframe);
            PackAD__4GIFSll(&gifs, GS_TEX1_1, TEX1_LINEAR);
            PackAD__4GIFSll(&gifs, GS_CLAMP_1, CLAMP_BOTH);
            EndGifPacket(&gifs);
            DMAS_DetachCopy(&gifs, blot->palloc, &character->packetSize, 0, &character->packet);
        }
    }
    CStackFrame_Destructor(&stackFrame, 2);
}
