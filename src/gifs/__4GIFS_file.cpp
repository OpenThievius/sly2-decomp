// SPDX-License-Identifier: GPL-3.0-or-later
// Retail 0X166920-0X167310: one source file, its end from the constructor list (config/us/whole_files.tsv).
// GIFS, the GS packet builder: the GIF tags, and the elements of a packed primitive (Pack*, a quadword each) and of a register list
// (List*, a doubleword each).
#include "slotheaps.h"
#include "splicesizes.h"
#include "types.h"
#include "sly2.h"
#include "gifs.h"
#include "m2c_macros.h"
#include "include_asm.h"

#define STATIC_INIT_PRIORITY 0xFFFF

/* a GIF tag's first doubleword: the loop count in the low bits, then these fields */
#define GIF_TAG_EOP 0x8000           /* the packet's last tag */
#define GIF_TAG_EOP_SHIFT 15
#define GIF_TAG_PRE 0x400000000000UL /* the tag writes its PRIM field */
#define GIF_TAG_PRIM_SHIFT 47
#define GIF_TAG_FORMAT_REGISTER_LIST ((u64)0x8000 << 0x2B)
#define GIF_TAG_FORMAT_IMAGE (0x8000L << 0x2C)
#define GIF_TAG_NREG_SHIFT 60        /* the registers per loop */

/* a GIF tag's register descriptors */
enum {
    GIF_REG_RGBAQ = 0x1,
    GIF_REG_ST = 0x2,
    GIF_REG_UV = 0x3,
    GIF_REG_XYZF2 = 0x4,
    GIF_REG_XYZ2 = 0x5,
    GIF_REG_AD = 0xE
};

GIFS::GIFS() {
    fEndPrim = 1;
    pdwTag = 0;
    creg = 0;
    cregAll = 0;
}

/* Ends the packet: closes the open primitive as the last one, or an empty one when none is open. */
extern "C" void EndGifPacket(GIFS *gifs)
{
    if (gifs->pdwTag != 0) {
        gifs->EndPrim(1);
        return;
    }
    gifs->AddPrimPack(0, 1, GIF_REG_AD);
    gifs->EndPrim(1);
}

/* GIFS::EndPrim, the override of DMAS::EndPrim: closes the open primitive and writes its loop count, ending the packet when asked.
   It is a free function, so that this file does not define the vtable. */
extern "C" void EndPrim__4GIFSi(GIFS *gifs, int endOfPacket) {
    if (gifs->pdwTag != 0) {
        unsigned loopCount = (unsigned)gifs->cregAll / (unsigned)gifs->creg;
        u64 *cursor = gifs->pdwCur;
        if (((uptr)cursor & 0xF) != 0) {
            gifs->pdwCur = cursor + 1;
            *cursor = 0;
        }
        u32 *tag = (u32 *)gifs->pdwTag;
        unsigned value;
        if (endOfPacket != 0) {
            value = *tag | GIF_TAG_EOP;
        } else {
            value = *tag;
        }
        *tag = value | loopCount;
        gifs->pdwTag = 0;
    }
}

/* Counts a register written to the open primitive (AddPrimPack's or AddPrimList's). */
void GIFS::CheckReg(int, int) {
    cregAll += 1;
}

/* Adds a whole tag of loopCount loops; the caller adds the data. */
extern "C" void GIFS_AddPrimTag(GIFS *gifs, s64 prim, int loopCount, s64 registerCount, u64 registers, unsigned endOfPacket)
{
    gifs->EndPrim(0);
    u64 *tag = gifs->pdwCur;
    u64 primFields = ((u64)prim << GIF_TAG_PRIM_SHIFT) | GIF_TAG_PRE;
    u64 low = (s64)loopCount | ((u64)endOfPacket << GIF_TAG_EOP_SHIFT);
    gifs->pdwCur = tag + 2;
    tag[0] = low | primFields | ((u64)registerCount << GIF_TAG_NREG_SHIFT);
    tag[1] = registers;
}

/* Adds a whole tag and leaves room for its data, whose address it gives in *data. */
extern "C" void AddPrimBulk__4GIFSiiiUlPP2QW(GIFS *gifs, int prim, int loopCount, int registerCount, u64 registers, QW **data)
{
    gifs->EndPrim(0);
    u64 *tag = gifs->pdwCur;
    gifs->pdwCur = tag + 2;
    u64 header = ((u64)prim << GIF_TAG_PRIM_SHIFT) | GIF_TAG_PRE;
    header = (u64)loopCount | header;
    tag[0] = header | ((u64)registerCount << GIF_TAG_NREG_SHIFT);
    tag[1] = registers;
    if (data != 0)
        *data = (QW *)gifs->pdwCur;
    gifs->pbCur = gifs->pbCur + loopCount * registerCount * sizeof(QW);
}

/* Opens a packed primitive: Pack* add its elements, EndPrim fills in the loop count. */
void GIFS::AddPrimPack(int prim, int registerCount, u64 registers)
{
    EndPrim(0);
    u64 *tag = pdwCur;
    pdwCur = tag + 2;
    tag[0] = (((u64)prim << GIF_TAG_PRIM_SHIFT) | GIF_TAG_PRE) | ((u64)registerCount << GIF_TAG_NREG_SHIFT);
    tag[1] = registers;
    creg = registerCount;
    cregAll = 0;
    pdwTag = tag;
}

void GIFS::PackRGBA(unsigned int color) {
    CheckReg(1, GIF_REG_RGBAQ);
    u32 *quad = pwCur;
    pwCur = quad + 4;
    quad[0] = color & 0xFF;
    quad[1] = (color & 0xFF00) >> 8;
    quad[2] = (color >> 0x10) & 0xFF;
    quad[3] = color >> 0x18;
}

extern "C" void AddGifUvEntry(GIFS *gifs, s32 u, s32 v) {
    gifs->CheckReg(1, GIF_REG_UV);
    s32 *quad = gifs->piCur;
    gifs->piCur = quad + 4;
    quad[0] = u;
    quad[1] = v;
}

void GIFS::PackSTQ(f32 s, f32 t, f32 q) {
    CheckReg(1, GIF_REG_ST);
    f32 *quad = pfCur;
    pfCur = quad + 4;
    quad[0] = s;
    quad[1] = t;
    quad[2] = q;
}

extern "C" void AddGifXyzEntry(GIFS *gifs, int x, int y, s64 z) {
    gifs->CheckReg(1, GIF_REG_XYZ2);
    s32 *quad = gifs->piCur;
    gifs->piCur = quad + 4;
    quad[0] = x;
    quad[1] = y;
    ((s64 *)quad)[1] = z;
}

void GIFS::PackXYZF(int x, int y, int z, int fog) {
    CheckReg(1, GIF_REG_XYZF2);
    s32 *quad = piCur;
    piCur = quad + 4;
    quad[0] = x;
    quad[1] = y;
    quad[2] = z;
    quad[3] = (fog & 0xFF) * 0x10;
}

INCLUDE_ASM(0X166E88);

/* Writes any GS register, by its number. */
void GIFS::PackAD(s64 address, s64 data) {
    CheckReg(1, GIF_REG_AD);
    s64 *quad = pllCur;
    pllCur = quad + 2;
    quad[0] = data;
    quad[1] = address;
}

INCLUDE_ASM(0X166EE8);

/* Opens a register list: List* add its elements, EndPrim fills in the loop count. */
extern "C" void BeginGifRegListTag(GIFS *gifs, s32 registerCount, u64 registers) {
    gifs->EndPrim(0);
    u64 *tag = gifs->pdwCur;
    gifs->pdwCur = tag + 2;
    tag[1] = registers;
    tag[0] = ((u64)registerCount << GIF_TAG_NREG_SHIFT) | GIF_TAG_FORMAT_REGISTER_LIST;
    gifs->creg = registerCount;
    gifs->pdwTag = tag;
    gifs->cregAll = 0;
}

union FloatBits { float value; unsigned bits; };

void GIFS::ListRGBAQ(unsigned int rgba, float q) {
    CheckReg(0, GIF_REG_RGBAQ);
    FloatBits bits;
    bits.value = q;
    u64 *cursor = pdwCur;
    pdwCur = cursor + 1;
    *cursor = (u64)rgba | ((u64)bits.bits << 32);
}

INCLUDE_ASM(0X166FE0);

void GIFS::ListUV(int u, int v) {
    CheckReg(0, GIF_REG_UV);
    s64 value = (s64)u | (s64)(v << 16);
    s64 *entry = pllCur;
    pllCur = entry + 1;
    *entry = value;
}

extern "C" void GIFS_ListXYZ(GIFS *gifs, s32 x, s32 y, s64 z) {
    gifs->CheckReg(0, GIF_REG_XYZ2);
    s64 *entry = gifs->pllCur;
    gifs->pllCur = entry + 1;
    *entry = x | (y << 0x10) | (z << 0x20);
}

void GIFS::ListXYZF(int x, int y, int z, int fog)
{
    CheckReg(0, GIF_REG_XYZF2);
    u64 *entry = pdwCur;
    pdwCur = entry + 1;
    *entry = (u64)(x | (y << 16)) | ((u64)(z & 0xFFFFFF) << 32) | ((u64)fog << 56);
}

INCLUDE_ASM(0X167148);

/* Adds the tag of raw image data, which follows by quadwords. */
extern "C" void AddGifImageTag(GIFS *gifs, s32 quadwordCount) {
    gifs->EndPrim(0);
    u64 *tag = gifs->pdwCur;
    gifs->pdwCur = tag + 2;
    tag[0] = quadwordCount | GIF_TAG_FORMAT_IMAGE;
    tag[1] = 0;
}

extern "C" {

extern s32 g_cinitSlotheapPair;

extern s32 g_cinitSlotheapVarb;

extern s32 g_cinitSlotheapFrame;

extern s32 g_cinitSlotheapProc;

extern s32 g_cinitSlotheapSidebag;

extern s32 g_cinitSlotheapMethod;

#define NODE_HEAP_ALIGNMENT 0x10

// The static initializer: counts this file in as a user of each script node heap; the first user creates the heap.
void glob__static_initialization_and_destruction_0(s32 initialize, s32 priority) {
    if ((priority == STATIC_INIT_PRIORITY) && (initialize != 0)) {
        if (++g_cinitSlotheapPair == 1) {
            CreateSlotheapSwAlign(&g_slotheapPair, PAIR_SIZE, 0x2000, NODE_HEAP_ALIGNMENT);
        }
        if (++g_cinitSlotheapVarb == 1) {
            CreateSlotheapSwAlign(&g_slotheapVarb, VARB_SIZE, 0x800, NODE_HEAP_ALIGNMENT);
        }
        if (++g_cinitSlotheapFrame == 1) {
            CreateSlotheapSwAlign(&g_slotheapFrame, FRAME_SIZE, 0x200, NODE_HEAP_ALIGNMENT);
        }
        if (++g_cinitSlotheapProc == 1) {
            CreateSlotheapSwAlign(&g_slotheapProc, PROC_SIZE, 0x800, NODE_HEAP_ALIGNMENT);
        }
        if (++g_cinitSlotheapSidebag == 1) {
            CreateSlotheapSwAlign(&g_slotheapSidebag, SIDEBAG_SIZE, 0xC8, NODE_HEAP_ALIGNMENT);
        }
        if (++g_cinitSlotheapMethod == 1) {
            CreateSlotheapSwAlign(&g_slotheapMethod, METHOD_SIZE, 0x100, NODE_HEAP_ALIGNMENT);
        }
    }
}
}

extern "C" {
s32 glob__static_initialization_and_destruction_0_1672F0(s32, s32);

void glob__static_initialization_and_destruction_0_thunk(void) {
    glob__static_initialization_and_destruction_0_1672F0(1, STATIC_INIT_PRIORITY);
}
}
