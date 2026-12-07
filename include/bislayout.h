/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The layout of CBinaryInputStream and CBinaryFileStream, for the stream's own sources (0x1177A8-0x118668, 0x1848A8-0x184F50). bis.h adds the
   readers' C prototypes on top; a source that defines those readers includes this header alone. */
#ifndef SLY2_BISLAYOUT_H
#define SLY2_BISLAYOUT_H
#include "sly2.h"

/* A virtual that no host class overrides still needs a body, or the host compiler cannot build the vtable (as lo.h's SLY2_HOST_TRAP). */
#ifdef __mips__
#define SLY2_BIS_TRAP ;
#else
#define SLY2_BIS_TRAP { __builtin_trap(); }
#endif

/* The stream as the readers see it. g++ 2.95 puts the vtable pointer after the own fields, at 0x30 (retail's constructors store it by hand,
   as `field_0x30` of the BINARYSTREAM view they were matched with); a host compiler puts it first and the pointer fields are 8 bytes wide, so a
   host object is always built as the class (placement new), never through a flat view. Slot 1 of retail's table D_002D2918 is CBinaryFileStream_Pump
   (RawPump), slot 2 CBinaryFileStream_Close. */
class CBinaryInputStream {
public:
    /* 0x00 */ unsigned flags;       /* bit 1: the data is compressed (Pump decompresses) */
    /* 0x04 */ u8 *pb;               /* the next byte to read */
    /* 0x08 */ int cb;               /* bytes left at pb; -1 after a short read */
    /* 0x0C */ int cbPumped;
    /* 0x10 */ u8 *pbRaw;            /* the raw bytes not yet pumped */
    /* 0x14 */ int cbRaw;
    /* 0x18 */ s32 field_0x18;       /* writer: InitGeom__FP4GEOM (the stream's reset, which CBinaryFileStream_Close calls) clears it */
    /* 0x1C */ s32 field_0x1C;       /* the same */
    /* 0x20 */ s32 field_0x20;       /* func_001179D8: its first argument, with flag 2 set */
    /* 0x24 */ s32 field_0x24;       /* its second argument */
    u8 unknown_0x28[0x8];
    /* 0x30: the vtable pointer */
    virtual void RawPump() SLY2_BIS_TRAP
    virtual void Close() SLY2_BIS_TRAP
    void Align(int cb);
    void Decompress();
    u8 U8Read();
    u16 U16Read();
    u32 U32Read();
    s8 S8Read();
    s16 S16Read();
    s32 S32Read();
    f32 F32Read();
    void ReadVector(VECTOR *pvec);
    void Unknown1();
    unsigned FOpenSector(unsigned sector, unsigned count);
};

/* The stream over a file or a cd read (CBinaryInputStream_ConstructFromBuffer, 0x1848A8): the buffer it reads into and the cd read's state. */
class CBinaryFileStream : public CBinaryInputStream {
public:
    /* 0x34 */ s32 cbBuffer;            /* the length PumpFile passes to sceRead */
    /* 0x38 */ sptr pbBuffer;           /* the buffer PumpFile passes to sceRead (an address kept in an integer) */
    /* 0x3C */ s32 fd;                  /* the file handle, -1 when none: Pump tests it, PumpFile reads from it, Close closes it */
    /* 0x40 */ s32 field_0x40;
    /* 0x44 */ s32 field_0x44;          /* Close: nonzero means sceCdBreak first */
    /* 0x48 */ s32 field_0x48;
    /* 0x4C */ s32 field_0x4C;
    /* 0x50 */ s32 field_0x50;          /* the cd read's id, -1 when none: Pump, Close */
    /* 0x54 */ s32 field_0x54;
    /* 0x58 */ s32 field_0x58;
    /* 0x5C */ s32 field_0x5C;
    /* 0x60 */ s32 field_0x60;
#ifdef __mips__
    /* retail's constructor over a buffer and destructor (0x1848A8, 0x184950), declared for the callers that build one on the stack (LoadSwFromBrx); defined by
       retail's code, not here. A host builds it with CBinaryInputStream_ConstructFromBuffer. */
    CBinaryFileStream(int cb, void *pb, int grf);
    ~CBinaryFileStream();
#endif
};

/* The stream over a memory block (func_00118480 builds it, func_00118500 gives it the block; its table is D_002CA5A0, slot 1 func_001184E8): the block's
   size and address wait at 0x34 and 0x38 until the first pump hands them over as the raw bytes. A host's RawPump is that function. */
class CBinaryInputStreamMem : public CBinaryInputStream {
public:
    /* 0x34 */ s32 cbSource;
    /* 0x38 */ u8 *pbSource;
#ifndef __mips__
    virtual void RawPump();
#endif
};

/* a stream's vtable pointer, written by hand where retail's constructors and destructor store it (the class has no constructor of its own there) */
struct STREAMVPTR {
    u8 unknown_0x0[0x30];
    /* 0x30 */ void *vt;
};
#endif
