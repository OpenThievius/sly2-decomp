// SPDX-License-Identifier: GPL-3.0-or-later
// VIFS, the VIF packet builder (vifs.h): it writes VIF codes, and the data they carry, into a DMAS buffer.
// Code names: source:sly1-decomp vif_writer.
// Retail 0X226C10-0X227350: one source file, its end from the constructor list (config/us/whole_files.tsv).
#include "splicesizes.h"
#include "types.h"
#include "sly2.h"
#include "vifs.h"
#include "gifs.h"
#include "include_asm.h"

// The VIF codes: the command in the top byte, its operands below.
#define VIF_CODE_STCYCL 0x1000000  // the unpacks' cycle: write length (bits 8-15), cycle length (bits 0-7)
#define VIF_CODE_OFFSET 0x2000000  // the second buffer starts at BASE plus this
#define VIF_CODE_BASE 0x3000000    // the double buffer's base in VU1 memory
#define VIF_CODE_FLUSH 0x11000000
#define VIF_CODE_FLUSHA 0x13000000
#define VIF_CODE_MSCAL 0x14000000  // starts the microprogram at the address / 8
#define VIF_CODE_STMASK 0x20000000 // the next word is the unpacks' write mask
#define VIF_CODE_STROW 0x30000000  // the next four words are the row registers
#define VIF_CODE_DIRECT 0x50000000 // the quadwords that follow go to the GIF
#define VIF_CODE_UNPACK 0x60000000 // its format in bits 24-27
#define VIF_INTERRUPT_SHIFT 31

#define VIF_UNPACK_FORMAT_SHIFT 24
#define VIF_UNPACK_COUNT_SHIFT 16
#define VIF_UNPACK_UNSIGNED 0x4000
#define VIF_UNPACK_TO_BUFFER 0x8000  // the address is relative to the current buffer
#define VIF_UNPACK_MASKED 0x10000000 // the unpack applies the STMASK mask
#define UNPACK_FORMAT_SIGNED 0x10    // added to a UPK: the data is sign-extended

#define VIF_LAST_WORD 3 // Align: where a code goes so that its data starts on a quadword

VIFS::VIFS() {
    fPad = 1;
    mask = 0;
    field_0x20 = 0;
}

// Adds zero words until the cursor is at the given word (0 to 3) of a quadword.
void VIFS::Align(int align)
{
    sptr address = (sptr)pwCur;
    int word = (unsigned)(address & 0xC) >> 2;
    int *cursor = (int *)address;
    while (word != align) {
        *cursor++ = 0;
        word = (word + 1) % 4;
    }
    pwCur = (unsigned *)cursor;
}

// Claims the packet's next word for the caller to fill.
static inline unsigned *TakeWord(VIFS *vifs)
{
    unsigned *slot = vifs->pwCur;
    vifs->pwCur = slot + 1;
    return slot;
}

// Adds one word to the packet.
static inline void Push(VIFS *vifs, unsigned word)
{
    unsigned *slot = vifs->pwCur;
    vifs->pwCur = slot + 1;
    *slot = word;
}

void VIFS::AddVifBaseOffset(int base, int offset)
{
    Push(this, base | VIF_CODE_BASE);
    Push(this, offset | VIF_CODE_OFFSET);
}

// Starts the microprogram at the given byte address in VU1 micro memory.
void VIFS::AddVifMscal(void *program)
{
    s32 address = (s32)((sptr)program / 8);
    *TakeWord(this) = address | VIF_CODE_MSCAL;
}

// The two flushes wait for the microprogram (and, for FLUSHA, every GIF path) to end; both give the new cursor.
extern "C" sptr WriteVifFlush(VIFS *vifs)
{
    unsigned *slot = vifs->pwCur;
    unsigned *next = slot + 1;
    vifs->pwCur = next;
    *slot = VIF_CODE_FLUSH;
    return (sptr)next;
}

extern "C" sptr WriteVifFlushA(VIFS *vifs)
{
    unsigned *slot = vifs->pwCur;
    unsigned *next = slot + 1;
    vifs->pwCur = next;
    *slot = VIF_CODE_FLUSHA;
    return (sptr)next;
}

// Sets the unpacks' cycle: write length wl, cycle length cl.
void VIFS::AddVifStcycl(int wl, int cl)
{
    Push(this, cl | (wl << 8) | VIF_CODE_STCYCL);
}

struct VifStrowData {
    s32 word0;
    s32 word1;
    s32 word2;
    s32 word3;
};

// Sets the four row registers.
extern "C" void WriteVifStrow(VIFS *vifs, VifStrowData *row) {
    Push(vifs, VIF_CODE_STROW);
    *TakeWord(vifs) = row->word0;
    *TakeWord(vifs) = row->word1;
    *TakeWord(vifs) = row->word2;
    *TakeWord(vifs) = row->word3;
}

// Sets the unpack write mask and remembers it for the unpacks that follow.
void VIFS::AddVifStmask(unsigned maskValue)
{
    if (maskValue != 0) {
        Push(this, VIF_CODE_STMASK);
        Push(this, maskValue);
    }
    mask = maskValue;
}

INCLUDE_ASM(0X226E08);

extern "C" int D_002C4430[]; // the bytes of one element of each unpack format

// Adds an UNPACK code for count elements to the given VU address, and gives the bytes of data that must follow it.
extern "C" int VIFS_AddUnpackCommand(VIFS *vifs, int format, int count, int address)
{
    unsigned word;
    if (format >= UNPACK_FORMAT_SIGNED) {
        format &= UNPACK_FORMAT_SIGNED - 1;
        word = VIF_CODE_UNPACK | VIF_UNPACK_TO_BUFFER;
    } else {
        word = VIF_CODE_UNPACK | VIF_UNPACK_TO_BUFFER | VIF_UNPACK_UNSIGNED;
    }
    word = word | (format << VIF_UNPACK_FORMAT_SHIFT) | (count << VIF_UNPACK_COUNT_SHIFT) | address;
    if (vifs->mask != 0)
        word |= VIF_UNPACK_MASKED;
    Push(vifs, word);
    return D_002C4430[format] * count;
}

extern "C" int VIFS_AddUnpackCommand_226E88(VIFS *, UPK, int, int);

// Adds an UNPACK code and reserves its data: gives the data's size in bytes and where it goes, both 0 for no elements.
void VIFS::UnpackHelper(UPK format, int count, int address, int *dataBytes, unsigned **data)
{
    if (count == 0) {
        if (data != 0)
            *data = 0;
        if (dataBytes != 0)
            *dataBytes = 0;
        return;
    }
    int byteCount = VIFS_AddUnpackCommand_226E88(this, format, count, address);
    if (data != 0)
        *data = pwCur;
    pwCur = (unsigned *)((char *)pwCur + ((byteCount + 3) / 4) * 4);
    if (dataBytes != 0)
        *dataBytes = byteCount;
}

// An unpack with its data copied in, the odd words first and then four at a time.
void VIFS::AddVifUnpack(UPK format, int count, void *source, int address)
{
    int dataBytes;
    unsigned *data;
    UnpackHelper(format, count, address, &dataBytes, &data);
    unsigned *from = (unsigned *)source;
    unsigned *to = data;
    int wordCount = (dataBytes + 3) >> 2;
    int oddWords = wordCount & 3;
    int groupedWords = wordCount - oddWords;
    int index;
    if (oddWords != 0) {
        index = oddWords;
        do {
            *to++ = *from++;
        } while (--index != 0);
    }
    for (index = 0; index < groupedWords; index += 4) {
        unsigned word0 = from[0];
        unsigned word1 = from[1];
        unsigned word2 = from[2];
        unsigned word3 = from[3];
        to[0] = word0;
        to[1] = word1;
        to[2] = word2;
        to[3] = word3;
        from += 4;
        to += 4;
    }
}

extern "C" void ReadBufferedStreamBytes(void *stream, s32, void *);

extern "C" void UnpackHelper__4VIFS3UPKiiPiPPUi(void *vifs, void *format, s32 count, s32 address, s32 *dataBytes, u32 **data);

// An unpack with its data read from a BufferedStream.
extern "C" void VIFS_AddVifUnpackFromStream(void *vifs, void *format, s32 count, void *stream, s32 address) {
    s32 dataBytes;
    u32 *data;

    UnpackHelper__4VIFS3UPKiiPiPPUi(vifs, format, count, address, &dataBytes, &data);
    ReadBufferedStreamBytes(stream, dataBytes, data);
}

// A view of VIFS that names the open cnt tag (DMAS::pbCnt).
struct VIFS_227010 {
    u8 unknown_0x0[8];
    u8 *openTag;
    void AddVifUnpackRefs(UPK format, int count, void *source, int address, void ***refsAddress);
};

extern "C" void Align__4VIFSi_227010(VIFS_227010 *, int);

extern "C" int VIFS_AddUnpackCommand_227010(VIFS_227010 *, UPK, int, int);

extern "C" void AddDmaRefs__4DMASiP2QW(void *, int, void *);

// An unpack whose data stays where it is: a refs tag points at it. Optionally gives the place of that tag's address word, just
// before the cnt tag opened after it.
void VIFS_227010::AddVifUnpackRefs(UPK format, int count, void *source, int address, void ***refsAddress)
{
    if (count != 0) {
        Align__4VIFSi_227010(this, VIF_LAST_WORD);
        int byteCount = VIFS_AddUnpackCommand_227010(this, format, count, address);
        AddDmaRefs__4DMASiP2QW(this, (byteCount + 15) / 16, source);
        if (refsAddress != 0)
            *refsAddress = (void **)(openTag - 0xC);
    }
}

struct DMAS;
extern "C" void AppendPacketQuadwords(DMAS *dmas, s32 quadwordCount, QW *source);

// Sends quadwords straight to the GIF, copied into the packet.
extern "C" void AddVifDirect__4VIFSiP2QWi(VIFS *vifs, s32 quadwordCount, QW *data, s32 interrupt) {
    vifs->Align(VIF_LAST_WORD);
    u32 *slot = vifs->pwCur;
    u32 code = (interrupt << VIF_INTERRUPT_SHIFT) | VIF_CODE_DIRECT;
    vifs->pwCur = slot + 1;
    *slot = quadwordCount | code;
    AppendPacketQuadwords(vifs, quadwordCount, data);
}

extern "C" void AddDmaRefs__4DMASiP2QW_227148(VIFS *, s32, QW *);

// The same, with a refs tag to the data instead of a copy.
extern "C" void WriteVifDirectRef(VIFS *vifs, s32 quadwordCount, QW *data, s32 interrupt) {
    vifs->Align(VIF_LAST_WORD);
    u32 *slot = vifs->pwCur;
    u32 code = (interrupt << VIF_INTERRUPT_SHIFT) | VIF_CODE_DIRECT;
    vifs->pwCur = slot + 1;
    *slot = quadwordCount | code;
    AddDmaRefs__4DMASiP2QW_227148(vifs, quadwordCount, data);
}

// Sends everything a GIF packet builder holds.
void VIFS::AddVifGifs(GIFS *gifs)
{
    AddVifDirect((int)(((uptr)gifs->pbCur - (uptr)gifs->pbBase) >> 4), (QW *)gifs->pbBase, 0);
}

#define DEFAULT_INIT_PRIORITY 0xFFFF // the priority g++ gives static constructors without one
#define NODE_HEAP_ALIGNMENT 0x10

struct SLOTHEAP;
SLOTHEAP *CreateSlotheapSwAlign(SLOTHEAP *pslotheap, s32 cb, s32 cslot, s32 cbAlign);
extern "C" {
struct SLOTHEAP;

extern s32 B_002DD2E0;
extern s32 B_002DD2E4;
extern s32 B_002DD2E8;
extern s32 B_002DD2EC;
extern s32 B_002DD2F0;
extern s32 B_002DD2F4;
extern struct SLOTHEAP B_004520A8;
extern struct SLOTHEAP B_004520D0;
extern struct SLOTHEAP B_004520F8;
extern struct SLOTHEAP B_00452120;
extern struct SLOTHEAP B_00452148;
extern struct SLOTHEAP B_00452170;

// The static initializer: counts this module in as a user of each script node heap; the first user creates the heap.
void StaticInitSlotheaps_2271f8(s32 initialize, s32 priority) {
    if ((priority == DEFAULT_INIT_PRIORITY) && (initialize != 0)) {
        if (++B_002DD2E0 == 1) {
            CreateSlotheapSwAlign(&B_004520A8, PAIR_SIZE, 0x2000, NODE_HEAP_ALIGNMENT);
        }
        if (++B_002DD2E4 == 1) {
            CreateSlotheapSwAlign(&B_004520D0, VARB_SIZE, 0x800, NODE_HEAP_ALIGNMENT);
        }
        if (++B_002DD2E8 == 1) {
            CreateSlotheapSwAlign(&B_004520F8, FRAME_SIZE, 0x200, NODE_HEAP_ALIGNMENT);
        }
        if (++B_002DD2EC == 1) {
            CreateSlotheapSwAlign(&B_00452120, PROC_SIZE, 0x800, NODE_HEAP_ALIGNMENT);
        }
        if (++B_002DD2F0 == 1) {
            CreateSlotheapSwAlign(&B_00452148, SIDEBAG_SIZE, 0xC8, NODE_HEAP_ALIGNMENT);
        }
        if (++B_002DD2F4 == 1) {
            CreateSlotheapSwAlign(&B_00452170, METHOD_SIZE, 0x100, NODE_HEAP_ALIGNMENT);
        }
    }
}
}

extern "C" {
s32 StaticInitSlotheaps_2271f8_227330(s32, s32);

void func_00227330(void) {
    StaticInitSlotheaps_2271f8_227330(1, DEFAULT_INIT_PRIORITY);
}
}
