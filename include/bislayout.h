/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The layout of BufferedStream and BufferedFileStream, for the stream's own sources (0x1177A8-0x118668, 0x1848A8-0x184F50). bis.h adds the
   readers' C prototypes on top; a source that defines those readers includes this header alone. */
#ifndef SLY2_BISLAYOUT_H
#define SLY2_BISLAYOUT_H
#include "asmlabel.h"
#include "sly2.h"

/* A virtual that no host class overrides still needs a body, or the host compiler cannot build the vtable (as lo.h's SLY2_HOST_TRAP). */
#ifdef __mips__
#define SLY2_BIS_TRAP ;
#else
#define SLY2_BIS_TRAP { __builtin_trap(); }
#endif

/* The stream every Load*FromBrx function reads. Bytes come from `cursor`; when `remaining` runs out, FillBufferedStream takes the next block
   from Refill (slot 1), unpacking it first when BUFFERED_STREAM_PACKED is set. g++ 2.95 puts the vtable pointer after the own fields, at 0x30
   (retail's constructors store it by hand); a host compiler puts it first and the pointer fields are 8 bytes wide, so a host object is always
   built as the class (placement new), never through a flat view. Slot 1 of retail's table D_002D2918 is BufferedFileStream_Pump (Refill),
   slot 2 BufferedFileStream_Close. Names: source:sly1-decomp BufferedStream. */
#define BUFFERED_STREAM_PACKED 2 /* BufferedStream::flags: the data is compressed (UnpackBufferedStream) */

class BufferedStream {
public:
    /* 0x00 */ unsigned flags;       /* BUFFERED_STREAM_PACKED */
    /* 0x04 */ u8 *cursor;           /* the next byte to read */
    /* 0x08 */ int remaining;        /* bytes left at cursor; -1 after a short read */
    /* 0x0C */ int bytesFilled;      /* the total FillBufferedStream has handed over */
    /* 0x10 */ u8 *next;             /* the block Refill handed over, not yet taken */
    /* 0x14 */ int nextCount;        /* that block's bytes not yet taken */
    /* 0x18 */ s32 unpackFlags;      /* the unpacker's flag byte, with the count of its items left above it */
    /* 0x1C */ s32 unpackCarry;      /* the bytes a full window wrote past its end, moved to the next window's start */
    /* 0x20 */ s32 unpackWindowSize; /* EnableBufferedStreamUnpacking */
    /* 0x24 */ u8 *unpackWindow;     /* EnableBufferedStreamUnpacking: the callers pass the scratchpad */
    u8 unknown_0x28[0x8];
    /* 0x30: the vtable pointer */
    virtual void Refill() SLY2_BIS_TRAP
    virtual void Close() SLY2_BIS_TRAP
    void AlignPosition(int cb) SLY2_ASM_LABEL("AlignBufferedStreamPosition");
    void Unpack() SLY2_ASM_LABEL("UnpackBufferedStream");
    u8 ReadU8() SLY2_ASM_LABEL("ReadBufferedU8");
    u16 ReadU16() SLY2_ASM_LABEL("ReadBufferedU16");
    u32 ReadU32() SLY2_ASM_LABEL("ReadBufferedU32");
    s8 ReadS8() SLY2_ASM_LABEL("ReadBufferedS8");
    s16 ReadS16() SLY2_ASM_LABEL("ReadBufferedS16");
    s32 ReadS32() SLY2_ASM_LABEL("ReadBufferedS32");
    f32 ReadFloat() SLY2_ASM_LABEL("ReadBufferedFloat");
    void ReadVector3(VECTOR *pvec) SLY2_ASM_LABEL("ReadBufferedVector3");
    void SkipBlock() SLY2_ASM_LABEL("SkipBufferedBlock");
    unsigned FOpenSector(unsigned sector, unsigned count);
};

/* The stream over a file or a cd read (BufferedStream_ConstructFromBuffer, 0x1848A8): the buffer it reads into and the cd read's state. */
class BufferedFileStream : public BufferedStream {
public:
    /* 0x34 */ s32 cbBuffer;            /* the length PumpFile passes to sceRead */
    /* 0x38 */ sptr pbBuffer;           /* the buffer PumpFile passes to sceRead (an address kept in an integer) */
    /* 0x3C */ s32 fd;                  /* the file handle, -1 when none: Pump tests it, PumpFile reads from it, Close closes it */
    /* 0x40 */ s32 cbArrived;           /* bytes of the cd request that have arrived */
    /* 0x44 */ s32 cbRequested;         /* bytes asked of the drive, 0 when it is idle: Close stops the drive first otherwise */
    /* 0x48 */ s32 cbLeft;              /* bytes of the file still to be read from disc */
    /* 0x4C */ s32 ibRetry;             /* where in the request a failed read was restarted */
    /* 0x50 */ s32 lsn;                 /* the next sector to read, -1 when the stream is not on disc: Pump, Close */
    /* 0x54 */ s32 cslot;               /* the slots of the ring at pbBuffer */
    /* 0x58 */ s32 cslotFilled;
    /* 0x5C */ s32 islotRead;
    /* 0x60 */ s32 islotFill;
#ifdef __mips__
    /* retail's constructor over a buffer and destructor (0x1848A8, 0x184950), declared for the callers that build one on the stack (LoadSwFromBrx); defined by
       retail's code, not here. A host builds it with BufferedStream_ConstructFromBuffer. */
    BufferedFileStream(int cb, void *pb, int grf);
    ~BufferedFileStream();
#endif
};

/* The stream over a memory block (ConstructBufferedMemoryStream builds it, OpenBufferedMemoryStream gives it the block; its table is D_002CA5A0, slot 1 RefillBufferedMemoryStream): the block's
   size and address wait at 0x34 and 0x38 until the first pump hands them over as the raw bytes. A host's RawPump is that function. */
class BufferedMemoryStream : public BufferedStream {
public:
    /* 0x34 */ s32 sourceSize;
    /* 0x38 */ u8 *source;
#ifndef __mips__
    virtual void Refill();
#endif
};

/* a stream's vtable pointer, written by hand where retail's constructors and destructor store it (the class has no constructor of its own there) */
struct STREAMVPTR {
    u8 unknown_0x0[0x30];
    /* 0x30 */ void *vt;
};
#endif
