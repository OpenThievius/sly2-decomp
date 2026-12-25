// SPDX-License-Identifier: GPL-3.0-or-later
// The buffered stream reader: reset, refill, LZ-style unpacking and the typed readers (integers, floats, vectors, matrices,
// meshes, face trees, strings, blocks). Retail 0X1177F0-0X118668: one source file, its end from the constructor list
// (config/us/whole_files.tsv). Function names: source:sly1-decomp buffered_stream (config/names/sly1_renames.tsv).
#include "splicesizes.h"
#include "sly2.h"
#include "m2c_macros.h"
#include "types.h"
#include "alloc.h"
#include "bislayout.h"
#include "include_asm.h"
#ifndef __mips__
#include <new> /* host: placement new */
#endif

// The unpacker's window: the bytes a full one holds, and the layout of a back-reference.
#define UNPACK_WINDOW_BYTES 0x2000
#define UNPACK_WINDOW_MASK (UNPACK_WINDOW_BYTES - 1)
#define UNPACK_FLAG_BYTE_MARK 0xFF00 // eight 1 bits above a fresh flag byte count its items
#define UNPACK_FLAG_BYTE_LIVE 0x100  // still set while the flag byte has items left
#define UNPACK_FLAG_LITERAL 1
#define UNPACK_COPY_OFFSET_BITS 13   // a back-reference: 13 bits of window offset, 3 bits of length - 3
#define UNPACK_COPY_MIN_LENGTH 3

#define MESH_PLANE_WORDS 4           // the floats a face stores after its vertex indices, read and discarded
#define FACE_TREE_NO_CHILD_INDEX 0xFFFFFFFFu
#define FACE_TREE_NO_FACE 0xFFFF

#define BUFFERED_STREAM_DESTROY_FREE 1

void CloseBufferedStream(void *object) {
    BufferedStream *stream = (BufferedStream *)object;
    stream->next = 0;
    stream->cursor = 0;
    stream->nextCount = 0;
    stream->remaining = 0;
    stream->unpackFlags = 0;
    stream->unpackCarry = 0;
}

void FillBufferedStream(BufferedStream *stream)
{
    if (stream->remaining == 0) {
        if (stream->flags & BUFFERED_STREAM_PACKED) {
            stream->Unpack();
        } else {
            stream->Refill();
            stream->remaining = stream->nextCount;
            stream->cursor = stream->next;
            stream->next = stream->next + stream->nextCount;
            stream->nextCount = 0;
        }
        stream->bytesFilled += stream->remaining;
    }
}

extern "C" void FillBufferedStream_117898(BufferedStream *);

extern "C" void CopyAb__FPvT0Ui(void *, void *, unsigned int);

// Copies (or, with no destination, skips) up to byteCount bytes, and gives how many were read.
int ReadBufferedStreamData(BufferedStream *stream, int byteCount, void *destination)
{
    int left = byteCount;
    if (stream->remaining < 0) {
        return 0;
    }
    while (left > 0) {
        FillBufferedStream_117898(stream);
        int available = stream->remaining;
        if (available == 0) {
            stream->remaining = -1;
            break;
        }
        int chunk = available;
        if (left < available) chunk = left;
        if (destination) {
            CopyAb__FPvT0Ui(destination, stream->cursor, chunk);
            destination = (char *)destination + chunk;
        }
        stream->cursor += chunk;
        stream->remaining -= chunk;
        left -= chunk;
    }
    return byteCount - left;
}

extern "C" {
s32 ReadBufferedStreamData_117968();                  /* extern */

void ReadBufferedStreamBytes(void) {
    ReadBufferedStreamData_117968();
}
}

extern "C" void AlignBufferedStreamPosition(BufferedStream *stream, int alignment) {
    sptr position = (sptr)stream->cursor;
    int mask = -alignment;
    int remaining = stream->remaining;
    sptr aligned = (position + (alignment - 1)) & mask;
    stream->cursor = (u8 *)aligned;
    stream->remaining = remaining - (int)(aligned - position);
}

extern "C" void ReadBufferedStreamBytes_1179B8(void *stream, int byteCount, int destination);

void SkipBufferedStreamBytes(void *stream, int byteCount)
{
    ReadBufferedStreamBytes_1179B8(stream, byteCount, 0);
}

extern "C" {
void EnableBufferedStreamUnpacking(BufferedStream *stream, s32 windowSize, u8 *window) {
    stream->unpackWindow = window;
    stream->unpackWindowSize = windowSize;
    stream->flags = stream->flags | BUFFERED_STREAM_PACKED;
}
}

// Unpacks the next window of the stream: a flag byte per eight items says whether each is a literal byte or a back-reference
// copy from earlier in the window; what a full window writes past its end is carried to the next call.
void BufferedStream::Unpack()
{
    u8 *window = unpackWindow;
    int inputLeft = nextCount;
    u8 *input = next;
    int flagBits = unpackFlags;
    int windowPosition = 0;
    int windowOpen;
    if (unpackCarry > 0) {
        memcpy(window, window + UNPACK_WINDOW_BYTES, unpackCarry);
        windowPosition = unpackCarry;
    }
    int flagByteMark = UNPACK_FLAG_BYTE_MARK;
    while ((windowOpen = windowPosition < UNPACK_WINDOW_BYTES) != 0) {
        u8 flagByte;
        u8 low;
        flagBits >>= 1;
        if ((flagBits & UNPACK_FLAG_BYTE_LIVE) == 0) {
            if (--inputLeft < 0) {
                Refill();
                if (nextCount < 1)
                    break;
                input = next;
                inputLeft = nextCount - 1;
            }
            flagByte = *input;
            input++;
            flagBits = flagByte + flagByteMark;
        }
        if (--inputLeft < 0) {
            Refill();
            if (nextCount < 1)
                break;
            input = next;
            inputLeft = nextCount - 1;
        }
        low = *input;
        input++;
        if (flagBits & UNPACK_FLAG_LITERAL) {
            window[windowPosition] = low;
            windowPosition++;
        } else {
            u8 high;
            int reference;
            int copiesLeft;
            int copyFrom;
            // The second byte is taken without checking for the end of the stream.
            inputLeft--;
            if (inputLeft < 0) {
                Refill();
                input = next;
                inputLeft = nextCount - 1;
            }
            high = *input;
            input++;
            reference = low + (high << 8);
            copiesLeft = (reference >> UNPACK_COPY_OFFSET_BITS) + UNPACK_COPY_MIN_LENGTH - 1;
            copyFrom = reference & UNPACK_WINDOW_MASK;
            while (copiesLeft >= 0) {
                window[windowPosition] = window[copyFrom & UNPACK_WINDOW_MASK];
                copyFrom++;
                windowPosition++;
                copiesLeft--;
            }
        }
    }
    cursor = window;
    if (windowOpen == 0) {
        remaining = UNPACK_WINDOW_BYTES;
        unpackCarry = windowPosition - UNPACK_WINDOW_BYTES;
    } else {
        remaining = windowPosition;
        unpackCarry = 0;
    }
    next = input;
    nextCount = inputLeft;
    unpackFlags = flagBits;
}

INCLUDE_ASM(0X117BC8);

// The fixed-width readers take little-endian values straight from the buffer, and go through ReadBufferedStreamBytes when
// the buffer holds fewer bytes than the value.

extern "C" void ReadBufferedStreamBytes_117BD0(BufferedStream *, int, void *);

extern "C" int ReadBufferedU8(BufferedStream *stream)
{
    int remaining = stream->remaining;
    if (remaining >= 1) {
        u8 *cursor = stream->cursor;
        int value = cursor[0];
        stream->cursor = cursor + 1;
        stream->remaining = remaining - 1;
        return value;
    }
    u8 value;
    ReadBufferedStreamBytes_117BD0(stream, 1, &value);
    return value;
}

extern "C" void ReadBufferedStreamBytes_117C20(BufferedStream *, int, void *);

extern "C" u16 ReadBufferedU16(BufferedStream *stream)
{
    u16 value;
    int remaining = stream->remaining;
    if (remaining >= 2) {
        u8 *cursor = stream->cursor;
        u16 result = cursor[0] | (cursor[1] << 8);
        stream->cursor = cursor + 2;
        stream->remaining = remaining - 2;
        return result;
    }
    ReadBufferedStreamBytes_117C20(stream, 2, &value);
    return value;
}

extern "C" void ReadBufferedStreamBytes_117C80(BufferedStream *, int, void *);

extern "C" u32 ReadBufferedU32(BufferedStream *stream)
{
    u32 value;
    int remaining = stream->remaining;
    if (remaining >= 4) {
        u8 *cursor = stream->cursor;
        u32 result = cursor[0] + (cursor[1] << 8) + (cursor[2] << 16) + (cursor[3] << 24);
        stream->cursor = cursor + 4;
        stream->remaining = remaining - 4;
        return result;
    }
    ReadBufferedStreamBytes_117C80(stream, 4, &value);
    return value;
}

INCLUDE_ASM(0X117CF8);

extern "C" void ReadBufferedStreamBytes_117D00(BufferedStream *, int, void *);

extern "C" int ReadBufferedS8(BufferedStream *stream)
{
    int remaining = stream->remaining;
    if (remaining >= 1) {
        u8 *cursor = stream->cursor;
        int value = (s8)cursor[0];
        stream->cursor = cursor + 1;
        stream->remaining = remaining - 1;
        return value;
    }
    s8 value;
    ReadBufferedStreamBytes_117D00(stream, 1, &value);
    return value;
}

extern "C" void ReadBufferedStreamBytes_117D50(BufferedStream *, int, void *);

extern "C" int ReadBufferedS16(BufferedStream *stream)
{
    s16 value;
    int remaining = stream->remaining;
    if (remaining >= 2) {
        u8 *cursor = stream->cursor;
        int result = cursor[0] | (s16)(cursor[1] << 8);
        stream->cursor = cursor + 2;
        stream->remaining = remaining - 2;
        return result;
    }
    ReadBufferedStreamBytes_117D50(stream, 2, &value);
    return value;
}

extern "C" void ReadBufferedStreamBytes_117DB8(BufferedStream *, int, void *);

extern "C" int ReadBufferedS32(BufferedStream *stream)
{
    int value;
    int remaining = stream->remaining;
    if (remaining >= 4) {
        u8 *cursor = stream->cursor;
        int result = cursor[0] + (cursor[1] << 8) + (cursor[2] << 16) + (((s8 *)cursor)[3] << 24);
        stream->cursor = cursor + 4;
        stream->remaining = remaining - 4;
        return result;
    }
    ReadBufferedStreamBytes_117DB8(stream, 4, &value);
    return value;
}

INCLUDE_ASM(0X117E30);

extern "C" void ReadBufferedStreamBytes_117E38(BufferedStream *, int, void *, int);

extern "C" float ReadBufferedFloat(BufferedStream *stream)
{
    float value[16 / sizeof(float)] __attribute__((aligned(16)));
    int remaining = stream->remaining;
    if (remaining >= 4) {
        u8 *cursor = stream->cursor;
        int bits = cursor[0] + (cursor[1] << 8) + (cursor[2] << 16) + (cursor[3] << 24);
        stream->cursor = cursor + 4;
        stream->remaining = remaining - 4;
        return *(float *)&bits;
    }
    ReadBufferedStreamBytes_117E38(stream, 4, value, remaining);
    return value[0];
}

extern "C" int ReadBufferedStreamBytes_117EB0(void *, int, void *);

extern "C" int ReadBufferedVector3(void *stream, void *destination)
{
    return ReadBufferedStreamBytes_117EB0(stream, 12, destination);
}

extern "C" {
s32 ReadBufferedVector3_117ED0(s32, s32); /* extern */

// Three rows of three floats, each on a 16-byte boundary.
void ReadBufferedRotation3(s32 stream, s32 rows) {
    ReadBufferedVector3_117ED0(stream, rows);
    ReadBufferedVector3_117ED0(stream, rows + 0x10);
    ReadBufferedVector3_117ED0(stream, rows + 0x20);
}
}

extern "C" {
struct VECTOR;
}

extern "C" void ReadBufferedRotation3_117F18(); /* extern */

extern "C" void ReadBufferedVector3_117F18(BufferedStream *, VECTOR *); /* extern */

// A rotation and a position; the fourth column is filled in.
extern "C" void ReadBufferedMatrix4(BufferedStream *stream, MATRIX4 *matrix) {
    ReadBufferedRotation3_117F18();
    ReadBufferedVector3_117F18(stream, (VECTOR *)matrix->mat[3]);
    matrix->mat[0][3] = 0.0f;
    matrix->mat[1][3] = 0.0f;
    matrix->mat[2][3] = 0.0f;
    matrix->mat[3][3] = 1.0f;
}

extern "C" int ReadBufferedStreamBytes_117F70(void *, int, void *);

extern "C" int ReadBufferedVector4(void *stream, void *destination)
{
    return ReadBufferedStreamBytes_117F70(stream, 16, destination);
}

extern "C" int ReadBufferedStreamBytes_117F90(void *, int, void *);

// A CLQ: the three coefficients of a quadratic.
extern "C" int ReadBufferedQuadratic(void *stream, void *destination)
{
    return ReadBufferedStreamBytes_117F90(stream, 12, destination);
}

extern "C" int ReadBufferedStreamBytes_117FB0(void *, int, void *);

// An LM: the two ends of a range.
extern "C" int ReadBufferedRange(void *stream, void *destination)
{
    return ReadBufferedStreamBytes_117FB0(stream, 8, destination);
}

struct MeshEdge {
    s16 firstVertex;
    s16 secondVertex;
    s16 face;
    u16 otherFace;
    MeshEdge *previous;    // of the edges of its own face
    MeshEdge *nextAcross;  // of the edges that name otherFace
};

struct MeshFace {
    float normal[3];
    s32 distance;
    MeshEdge *firstEdge;
    MeshEdge *edgesAcross; // the edges of other faces that border this one
    s32 field_0x18;
    s32 firstVertex;
};

struct Mesh {
    s32 vertexCount;
    QW *vertices;
    s32 faceCount;
    MeshFace *faces;
    s32 edgeCount;
    MeshEdge *edges;
};

extern "C" {
void *PvAllocSwImpl__Fi(ALLOCREQ *);
void *AllocateZeroedFrontMemory(ALLOCREQ *);
void BuildPlane(MeshFace *face, QW position0, QW position1, QW position2);
void ReadBufferedVector3_117FD0(void *stream, void *destination);
}

extern "C" void ReadMeshFromStream(BufferedStream *stream, Mesh *mesh)
{
    union {
        ALLOCREQ allocreq;
        int vertexIndices[3];
    } scratch;
    int vertex = 0;
    int vertexCount = ReadBufferedU16(stream);
    scratch.allocreq.cb = vertexCount * sizeof(QW);
    scratch.allocreq.cbAlign = 0x10;
    mesh->vertexCount = vertexCount;
    mesh->vertices = (QW *)PvAllocSwImpl__Fi(&scratch.allocreq);
    if (mesh->vertexCount > 0) {
        do {
            ReadBufferedVector3_117FD0(stream, mesh->vertices + vertex);
            vertex++;
        } while (vertex < mesh->vertexCount);
    }
    mesh->faceCount = ReadBufferedU16(stream);
    scratch.allocreq.cb = mesh->faceCount << 5;
    scratch.allocreq.cbAlign = 0x10;
    mesh->faces = (MeshFace *)AllocateZeroedFrontMemory(&scratch.allocreq);
    int edgeCount = ReadBufferedU16(stream);
    scratch.allocreq.cbAlign = 0x10;
    mesh->edgeCount = edgeCount;
    scratch.allocreq.cb = edgeCount * sizeof(MeshEdge);
    MeshEdge *freeEdge;
    freeEdge = mesh->edges = (MeshEdge *)AllocateZeroedFrontMemory(&scratch.allocreq);
    int faceIndex;
    faceIndex = 0;
    while (faceIndex < mesh->faceCount) {
        int nextFaceIndex = faceIndex + 1;
        {
            MeshFace *face = mesh->faces + faceIndex;
            scratch.vertexIndices[0] = ReadBufferedU16(stream);
            scratch.vertexIndices[1] = ReadBufferedU16(stream);
            scratch.vertexIndices[2] = ReadBufferedU16(stream);
            QW *vertices = mesh->vertices;
            BuildPlane(face, vertices[scratch.vertexIndices[0]], vertices[scratch.vertexIndices[1]],
                       vertices[scratch.vertexIndices[2]]);
            face->firstVertex = scratch.vertexIndices[0];
            for (int word = MESH_PLANE_WORDS - 1; word >= 0; word--)
                ReadBufferedFloat(stream);
            int faceEdgeCount = ReadBufferedU8(stream);
            for (int edgeIndex = 0; edgeIndex < faceEdgeCount; edgeIndex++) {
                MeshEdge *edge = freeEdge;
                freeEdge++;
                edge->firstVertex = ReadBufferedU16(stream);
                int secondVertex = ReadBufferedU16(stream);
                edge->face = faceIndex;
                edge->secondVertex = secondVertex;
                edge->otherFace = ReadBufferedU16(stream);
                if (edgeIndex == 0)
                    face->firstEdge = edge;
                else
                    edge[-1].previous = edge;
                MeshFace *otherFace = mesh->faces + edge->otherFace;
                edge->nextAcross = otherFace->edgesAcross;
                otherFace->edgesAcross = edge;
            }
        }
        faceIndex = nextFaceIndex;
    }
}

INCLUDE_ASM(0X118218);

struct FaceTreeNode {
    FaceTreeNode *back;
    FaceTreeNode *front;
    void *face;
};

struct FaceTree {
    int nodeCount;
    int field_0x4;
    int field_0x8;
    FaceTreeNode *nodes;
};

extern "C" void *AllocateZeroedFrontMemory(ALLOCREQ *);

extern "C" char D_002BBAF0; // the face of a node that names none

void ReadFaceTree(BufferedStream *stream, Mesh *mesh, FaceTree *tree)
{
    tree->nodeCount = stream->ReadU32();
    tree->field_0x4 = stream->ReadU32();
    tree->field_0x8 = stream->ReadU32();
    ALLOCREQ allocreq;
    allocreq.cb = tree->nodeCount * sizeof(FaceTreeNode);
    allocreq.cbAlign = 0x10;
    tree->nodes = (FaceTreeNode *)AllocateZeroedFrontMemory(&allocreq);
    for (int nodeIndex = 0; nodeIndex < tree->nodeCount; nodeIndex++) {
        FaceTreeNode *node = &tree->nodes[nodeIndex];
        unsigned faceIndex = stream->ReadU16();
        if (faceIndex == FACE_TREE_NO_FACE) {
            node->face = &D_002BBAF0;
            continue;
        }
        node->face = (mesh->faces + faceIndex);
        unsigned backIndex = stream->ReadU32();
        if (backIndex != FACE_TREE_NO_CHILD_INDEX)
            node->back = (tree->nodes + backIndex);
        unsigned frontIndex = stream->ReadU32();
        if (frontIndex != FACE_TREE_NO_CHILD_INDEX)
            node->front = (tree->nodes + frontIndex);
    }
}

INCLUDE_ASM(0X118378);

/* an allocator object (vtable pointer at 0): slot 1 allocates a block of the given size */
struct ALLOC { virtual char *Alloc(int byteCount, int argument); };

extern "C" void ReadBufferedStreamBytes_118380(BufferedStream *, int, char *);

// A 16-bit length and that many bytes, NUL-terminated in a new block; an empty string gives no block.
void ReadBufferedString(BufferedStream *stream, char **result, ALLOC *allocator, int argument)
{
    int length = stream->ReadU16();
    if (length == 0) {
        *result = 0;
    } else {
        char *string = allocator->Alloc(length + 1, argument);
        ReadBufferedStreamBytes_118380(stream, length, string);
        string[length] = 0;
        *result = string;
    }
}

extern "C" {
s32 ReadBufferedStreamBytes_118420(void *, s32, s32); /* extern */

s32 ReadBufferedU16_118420();                         /* extern */

void SkipBufferedBlock(void *stream) {
    ReadBufferedStreamBytes_118420(stream, ReadBufferedU16_118420(), 0);
}
}

extern "C" int ReadBufferedStreamBytes_118458(void *, int, void *);

extern "C" int ReadBufferedBlock64(void *stream, void *destination)
{
    return ReadBufferedStreamBytes_118458(stream, 64, destination);
}

INCLUDE_ASM(0X118478);

extern "C" {
void *ConstructBufferedStream(); /* extern */

extern char D_002CA5A0; // BufferedMemoryStream's vtable

STREAMVPTR *ConstructBufferedMemoryStream(STREAMVPTR *stream) {
#ifdef __mips__
    ConstructBufferedStream();
    stream->vt = &D_002CA5A0;
#else
    /* host: the class sets its own vptr; retail's constructor would overwrite it */
    new (stream) BufferedMemoryStream;
#endif
    return stream;
}
}

extern "C" char D_002CA5A0_1184B8[];

extern "C" void __builtin_delete(void *);

void DestroyBufferedMemoryStream(STREAMVPTR *stream, int flags)
{
#ifdef __mips__
    stream->vt = D_002CA5A0_1184B8;
#endif
    if (flags & BUFFERED_STREAM_DESTROY_FREE)
        __builtin_delete(stream);
}

extern "C" {
// Refill of a memory stream: hands the whole block over once.
void RefillBufferedMemoryStream(BufferedMemoryStream *stream) {
    stream->nextCount = stream->sourceSize;
    stream->next = stream->source;
    stream->sourceSize = 0;
}
}

#ifndef __mips__
void BufferedMemoryStream::Refill()
{
    RefillBufferedMemoryStream(this);
}
#endif

void OpenBufferedMemoryStream(BufferedMemoryStream *stream, int size, u8 *data, int flags)
{
    stream->sourceSize = size;
    stream->source = data;
    stream->flags = flags;
}

// The file's static initializer: the shared slot heaps, created by the first file that asks.
extern "C" {
s32 CreateSlotheapSwAlign(s32 *, s32, s32, s32); /* extern */

extern s32 B_002DD2E0;

extern s32 B_002DD2E4;

extern s32 B_002DD2E8;

extern s32 B_002DD2EC;

extern s32 B_002DD2F0;

extern s32 B_002DD2F4;

extern s32 B_004520A8;

extern s32 B_004520D0;

extern s32 B_004520F8;

extern s32 B_00452120;

extern s32 B_00452148;

extern s32 B_00452170;

void CreateSharedSlotheaps_118510(s32 initialize, s32 priority) {
    if ((priority == 0xFFFF) && (initialize != 0)) {
        if (++B_002DD2E0 == 1) {
            CreateSlotheapSwAlign(&B_004520A8, PAIR_SIZE, 0x2000, 0x10);
        }
        if (++B_002DD2E4 == 1) {
            CreateSlotheapSwAlign(&B_004520D0, VARB_SIZE, 0x800, 0x10);
        }
        if (++B_002DD2E8 == 1) {
            CreateSlotheapSwAlign(&B_004520F8, FRAME_SIZE, 0x200, 0x10);
        }
        if (++B_002DD2EC == 1) {
            CreateSlotheapSwAlign(&B_00452120, PROC_SIZE, 0x800, 0x10);
        }
        if (++B_002DD2F0 == 1) {
            CreateSlotheapSwAlign(&B_00452148, SIDEBAG_SIZE, 0xC8, 0x10);
        }
        if (++B_002DD2F4 == 1) {
            CreateSlotheapSwAlign(&B_00452170, METHOD_SIZE, 0x100, 0x10);
        }
    }
}
}

extern "C" {
s32 CreateSharedSlotheaps_118510_118648(s32, s32); /* extern */

void func_00118648(void) {
    CreateSharedSlotheaps_118510_118648(1, 0xFFFF);
}
}
