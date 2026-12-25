// SPDX-License-Identifier: GPL-3.0-or-later
// Retail 0X13D558-0X13DA18: one source file, its end from the constructor list (config/us/whole_files.tsv).
// The byte queue the movie player streams through, and the reader that feeds it from memory.
#include "splicesizes.h"
#include "types.h"
#include "m2c_macros.h"

// Where a queue is filled from.
struct CQueueInput {
    virtual int CbRead(int byteCount, void *destination);
};

// Where a queue is drained to.
struct CQueueOutput {
    virtual int CbWrite(int byteCount, void *source);
    virtual int FHold(); // whether it still uses the bytes in place after CbWrite: they stay held until FreeDrain
};

// A ring of bytes: filled at one position, drained at another. cmpeg.h has the movie player's view of it.
struct CByteQueue {
    char *buffer;
    int size;
    int writePosition;
    int readPosition;
    int space;   // the bytes free to fill
    int filled;  // the bytes filled and not drained yet
    int held;    // the bytes drained and not given back by FreeDrain yet
    int written; // the bytes filled since the reset
    void Init(int byteCount, void *memory);
    void Reset();
    int CbFill(int limit, CQueueInput *input);
    int CbFill(int byteCount, unsigned char *data);
    int CbDrain(int limit, CQueueOutput *output);
};

void CByteQueue::Init(int byteCount, void *memory)
{
    size = byteCount;
    buffer = (char *)memory;
    Reset();
}

void CByteQueue::Reset()
{
    space = size;
    held = 0;
    filled = 0;
    readPosition = 0;
    writePosition = 0;
    written = 0;
}

// Reads up to limit bytes; a limit below 1 stands for one read of all that fits.
int CByteQueue::CbFill(int limit, CQueueInput *input)
{
    int done = 0;
    int wanted = limit;
    if (limit < 1 || space < limit)
        wanted = space;
    while (wanted != 0) {
        int chunk = size - writePosition;
        if (wanted < chunk)
            chunk = wanted;
        int bytesRead = input->CbRead(chunk, buffer + writePosition);
        if (bytesRead == 0)
            break;
        done += bytesRead;
        wanted -= bytesRead;
        int nextPosition = writePosition + bytesRead;
        writePosition = nextPosition;
        writePosition = nextPosition % size;
        filled += bytesRead;
        space -= bytesRead;
        written += bytesRead;
        if (limit < 1)
            break;
    }
    return done;
}

// Hands over up to limit bytes; a limit below 1 stands for one write of all there is.
int CByteQueue::CbDrain(int limit, CQueueOutput *output)
{
    int done = 0;
    int wanted = limit;
    if (limit < 1 || filled < limit)
        wanted = filled;
    while (wanted != 0) {
        int chunk = size - readPosition;
        if (wanted < chunk)
            chunk = wanted;
        int bytesWritten = output->CbWrite(chunk, readPosition + buffer);
        if (bytesWritten == 0)
            break;
        int nextPosition = readPosition + bytesWritten;
        readPosition = nextPosition;
        readPosition = nextPosition % size;
        filled -= bytesWritten;
        if (output->FHold() != 0)
            held += bytesWritten;
        else
            space += bytesWritten;
        wanted -= bytesWritten;
        done += bytesWritten;
        if (limit < 1)
            break;
    }
    return done;
}

// A CQueueInputMemory as this file builds it by hand, its vtable pointer first.
struct MEMORY_INPUT {
    void *vtable;
    unsigned char *data;
    int size;
    int position;
    int remaining;
};

extern char D_002CBE20[]; // CQueueInputMemory's vtable

int CByteQueue::CbFill(int byteCount, unsigned char *data)
{
    int filled;
    if (byteCount == 0)
        filled = 0;
    else {
        MEMORY_INPUT input;
        input.vtable = D_002CBE20;
        input.data = data;
        input.remaining = byteCount;
        input.size = byteCount;
        input.position = 0;
        filled = CbFill(byteCount, (CQueueInput *)&input);
    }
    return filled;
}

extern "C" {

// Gives back the space of byteCount held bytes, or of all of them when byteCount is 0.
void FreeDrain__10CByteQueuei(CByteQueue *queue, s32 byteCount) {
    s32 amount;

    amount = byteCount;
    if ((amount != 0) || (amount = queue->held, (amount != 0))) {
        queue->space = queue->space + amount;
        queue->held = queue->held - amount;
    }
}
}

extern "C" {
typedef struct CQueueInputMemory {
    u8 unknown_0x0[4]; // the vtable pointer
    s32 data;          // the memory read from, a pointer held in an s32
    s32 size;
    s32 position;
    s32 remaining;
} CQueueInputMemory;

s32 memcpy(s32, s32, s32);

s32 CbRead__17CQueueInputMemoryiPv(CQueueInputMemory *input, s32 limit, s32 destination) {
    s32 remaining;
    s32 count;

    remaining = input->remaining;
    count = (limit < remaining) ? limit : remaining;
    memcpy(destination, input->data + input->position, count);
    input->position = input->position + count;
    input->remaining = input->remaining - count;
    return count;
}
}

extern "C" {
// The base class's reader: no bytes.
s32 CQueueInput_CbRead(void) {
    return 0;
}
}

extern "C" {
struct SLOTHEAP;

struct SLOTHEAP *CreateSlotheapSwAlign(struct SLOTHEAP *heap, s32 slotSize, s32 slotCount, s32 alignment);

// The node heaps every module shares, and how many modules have asked for each.
extern s32 B_002DD2E0; // pairs
extern s32 B_002DD2E4; // varbs
extern s32 B_002DD2E8; // frames
extern s32 B_002DD2EC; // procedures
extern s32 B_002DD2F0; // sidebags
extern s32 B_002DD2F4; // methods

extern struct SLOTHEAP B_004520A8;
extern struct SLOTHEAP B_004520D0;
extern struct SLOTHEAP B_004520F8;
extern struct SLOTHEAP B_00452120;
extern struct SLOTHEAP B_00452148;
extern struct SLOTHEAP B_00452170;

#define DEFAULT_INIT_PRIORITY 0xFFFF
#define NODE_HEAP_ALIGNMENT 0x10

// The module's static initializer: the first module to run creates the shared node heaps.
void StaticInitSharedSlotheaps(s32 initialize, s32 priority) {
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

void GlobalCtorSharedSlotheaps(void) {
    StaticInitSharedSlotheaps(1, DEFAULT_INIT_PRIORITY);
}
}
