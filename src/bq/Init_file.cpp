// SPDX-License-Identifier: GPL-3.0-or-later
// Retail 0X13D558-0X13DA18: one source file, its end from the constructor list (config/us/whole_files.tsv).
// The byte queue the movie player streams through, and the reader that feeds it from memory.
#include "splicesizes.h"
#include "types.h"
#include "m2c_macros.h"
#include "cmpeg.h"

// Where a queue is filled from.
struct CQueueInput {
    virtual int CbRead(int byteCount, void *destination);
};

// Where a queue is drained to.
struct CQueueOutput {
    virtual int CbWrite(int byteCount, void *source);
    virtual int FHold(); // whether it still uses the bytes in place after CbWrite: they stay held until FreeDrain
};

void CByteQueue::Init(int byteCount, void *memory)
{
    cbBuffer = byteCount;
    pbBuffer = (u8 *)memory;
    Reset();
}

void CByteQueue::Reset()
{
    cbFree = cbBuffer;
    cbHeld = 0;
    cbData = 0;
    ibDrain = 0;
    ibFill = 0;
    cbTotal = 0;
}

// Reads up to limit bytes; a limit below 1 stands for one read of all that fits.
int CByteQueue::CbFill(int limit, CQueueInput *input)
{
    int done = 0;
    int wanted = limit;
    if (limit < 1 || cbFree < limit)
        wanted = cbFree;
    while (wanted != 0) {
        int chunk = cbBuffer - ibFill;
        if (wanted < chunk)
            chunk = wanted;
        int bytesRead = input->CbRead(chunk, pbBuffer + ibFill);
        if (bytesRead == 0)
            break;
        done += bytesRead;
        wanted -= bytesRead;
        ibFill += bytesRead;
        ibFill %= cbBuffer;
        cbData += bytesRead;
        cbFree -= bytesRead;
        cbTotal += bytesRead;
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
    if (limit < 1 || cbData < limit)
        wanted = cbData;
    while (wanted != 0) {
        int chunk = cbBuffer - ibDrain;
        if (wanted < chunk)
            chunk = wanted;
        int bytesWritten = output->CbWrite(chunk, ibDrain + pbBuffer);
        if (bytesWritten == 0)
            break;
        ibDrain += bytesWritten;
        ibDrain %= cbBuffer;
        cbData -= bytesWritten;
        if (output->FHold() != 0)
            cbHeld += bytesWritten;
        else
            cbFree += bytesWritten;
        wanted -= bytesWritten;
        done += bytesWritten;
        if (limit < 1)
            break;
    }
    return done;
}

// Reads from a block of memory.
struct CQueueInputMemory {
    void *vtable;
    s32 data; // the memory read from, a pointer held in an s32
    s32 size;
    s32 position;
    s32 remaining;
};

extern char D_002CBE20[]; // CQueueInputMemory's vtable

int CByteQueue::CbFill(int byteCount, unsigned char *data)
{
    int filled;
    if (byteCount == 0)
        filled = 0;
    else {
        CQueueInputMemory input; // built by hand, its vtable pointer first
        input.vtable = D_002CBE20;
        input.data = (s32)(sptr)data;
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
    s32 amount = byteCount;
    if ((amount != 0) || (amount = queue->cbHeld, (amount != 0))) {
        queue->cbFree += amount;
        queue->cbHeld -= amount;
    }
}
}

extern "C" {
s32 memcpy(s32, s32, s32);

s32 CbRead__17CQueueInputMemoryiPv(CQueueInputMemory *input, s32 limit, s32 destination) {
    s32 remaining = input->remaining;
    s32 count = (limit < remaining) ? limit : remaining;
    memcpy(destination, input->data + input->position, count);
    input->position += count;
    input->remaining -= count;
    return count;
}
}

extern "C" {
// CQueueInput's own CbRead: reads nothing.
s32 ReadNothing(void) {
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

// The static initializer: counts this file in as a user of each script node heap; the first user creates the heap.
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
