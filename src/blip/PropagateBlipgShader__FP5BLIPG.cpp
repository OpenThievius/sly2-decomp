// SPDX-License-Identifier: GPL-3.0-or-later
#include "blip.h"
#define GS_REGISTER_TEX0_1 6
#define SHADER_FLAG_ADDITIVE 1
#define TEXTURE_FRAMES_MAX 31

/* a shader: its colour and a texture register value for each of its frames */
struct SHD {
    u8 unknown_0x0[8];
    /* 0x8 */ unsigned flags;
    /* 0xC */ unsigned char color[4];
    /* 0x10 */ int cframe;
    /* 0x14 */ s64 *textures;
};

/* one write of a GS register as a packet holds it */
struct REGISTERWRITE { s64 value; int gsRegister; int unused; };
extern "C" SHD *PshdframesOrFirst(int);
extern "C" char B_002DD600; /* StartupBlips: the packets a texture can start with */
extern "C" char B_002DD5C0;

/* Gives a particle system the look of a shader: how it blends, its colour when the spawn record gave none, and one texture write per
   frame. Their number is raised to a power of two by doubling the first frames. */
extern "C" void PropagateBlipgShader__FP5BLIPG(BLIPG *blipg, int shaderOid)
{
    SHD *shader = PshdframesOrFirst(shaderOid);
    blipg->pgifs = (shader->flags & SHADER_FLAG_ADDITIVE) ? &B_002DD600 : &B_002DD5C0;
    if (blipg->hasColor == 0) {
        blipg->hasColor = 1;
        for (int channel = 0; channel < 4; channel++)
            blipg->color[channel] = (shader->color[channel] + 1) >> 1;
    }
    int doubledFrames = 0;
    int slotCount = 1;
    for (int shifted = shader->cframe >> 1; shifted != 0; shifted >>= 1)
        slotCount <<= 1;
    int frameCount = shader->cframe;
    slotCount <<= (slotCount < frameCount) ? 1 : 0;
    while (slotCount > TEXTURE_FRAMES_MAX)
        slotCount >>= 1;
    if (frameCount < slotCount) {
        int missingFrames = slotCount - frameCount;
        doubledFrames = missingFrames;
    }
    blipg->cqwTexture = slotCount;
    QW *slot = blipg->aqw;
    for (int frame = 0; frame < frameCount; frame++) {
        s64 texture = shader->textures[frame];
        ((REGISTERWRITE *)slot)->gsRegister = GS_REGISTER_TEX0_1;
        ((REGISTERWRITE *)slot)->value = texture;
        if (frame < doubledFrames) {
            slot[1] = slot[0];
            slot++;
        }
        slot++;
    }
}
