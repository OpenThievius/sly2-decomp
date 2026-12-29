// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "gifs.h"
/* GS registers the packet writes, and what it asks of them */
#define GS_REGISTER_ALPHA_1 0x42
#define GS_REGISTER_TEST_1 0x47
#define TEST_OPAQUE_WRITES_DEPTH 0x7180B /* only pixels at half alpha or more write depth; draw what is nearer */
#define ALPHA_ADD_DESTINATION 0x40 /* (source - the term in bits 2-3) * source alpha + destination */
#define QUAD_PRIMITIVE 0x54           /* a blended, textured triangle strip */
#define QUAD_REGISTERS 0x424242412EUL /* a register write, then a colour and four corners with their texture coordinates */

extern "C" void AllocStatic__4DMASiP2QW(DMAS *dmas, s32 quadwordCount, QW *memory);
extern "C" void AddPrimPack__4GIFSiiUl(GIFS *, int, int, u64);
extern "C" void PackAD__4GIFSll(GIFS *, s64, s64);
extern "C" void AddPrimBulk__4GIFSiiiUlPP2QW(GIFS *, int, int, int, u64, QW **);
struct DMAS;
extern "C" void EndDmaCnt__4DMAS(DMAS *dmas);

/* Builds the packet that starts a particle texture frame: depth test, the blend with
   `subtractedTerm`, then the head of its list of quads. */
extern "C" void BuildAlphaStatePacket(int subtractedTerm, QW *packet)
{
    GIFS gifs;
    AllocStatic__4DMASiP2QW(&gifs, 4, packet);
    AddPrimPack__4GIFSiiUl(&gifs, 0, 1, 0xE);
    PackAD__4GIFSll(&gifs, GS_REGISTER_TEST_1, TEST_OPAQUE_WRITES_DEPTH);
    PackAD__4GIFSll(&gifs, GS_REGISTER_ALPHA_1, ((s64)subtractedTerm << 2) | ALPHA_ADD_DESTINATION);
    AddPrimBulk__4GIFSiiiUlPP2QW(&gifs, QUAD_PRIMITIVE, 0, 10, QUAD_REGISTERS, 0);
    EndDmaCnt__4DMAS(&gifs);
}
