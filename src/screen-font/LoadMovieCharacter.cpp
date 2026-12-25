#include "sly2.h"
#include "bis.h"
#include "pmfarg.h"
#include "blot.h"
#include "alloc.h"
struct SLOTHEAP;
struct COLOR4 {
    char component[4];
};
struct ROTATION {
    float mat[3][4];
} __attribute__((aligned(16)));

// One primitive of a shape, as read.
struct SHAPEPRIMITIVE {
    int kind;
    int unknown_0x4;
    int color;
    unsigned char vertexCount;
    u8 unknown_0xD[3];
    int quadwordCount;       // its vertices and two more
    unsigned char unknown_0x14;
    u8 unknown_0x15[3];
    short *positions;        // two to a vertex
    unsigned char hasVertexBytes;
    u8 unknown_0x1D[3];
    unsigned char *vertexBytes;
};

// The primitives VU1 draws in one run.
struct SHAPEBATCH {
    int primitiveCount;
    int quadwordCount;
    int vertexCount;
    SHAPEPRIMITIVE *first;
    SHAPEPRIMITIVE *end;
};

enum MovieCharacterKind {
    MOVIE_CHARACTER_SHAPE = 1,
    MOVIE_CHARACTER_TEXT = 3,
    MOVIE_CHARACTER_SPRITE = 4,
    MOVIE_CHARACTER_WINDOW = 6, // what a window's camera sees
    MOVIE_CHARACTER_BITMAP = 7,
    MOVIE_CHARACTER_FONT = 8
};

// TEXT's source
enum TextSource {
    TEXT_SOURCE_STRING,         // a string of the game's table
    TEXT_SOURCE_FUNCTION        // what a function writes (DrawMovieTextCharacter's table)
};
#define TEXT_FUNCTION_CENTERED 0x2F2 // the one function whose text is centered vertically

struct MOVIECHARACTER {
    /* 0x00 */ int number;
    /* 0x04 */ int kind;
    /* 0x08 */ void *owner;
    u8 unknown_0xC[4];
    /* 0x10 */ union {
        int spriteIndex;
        struct {
            unsigned short primitiveCount;
            unsigned short batchCount;
            int vertexCount;
            int packetQuadwords;
            int packet;
        } shape;
        struct {
            int unknown_0x0;
            int source;
            int id;
            int color;
            float lineHeight;
            float width;
            float height;
            int horizontalJustify;
            int verticalJustify;
        } text;
        struct {
            int characterCount;
            int characters;
            int advanceCount;
            float *advances;
            int codeCount;
            unsigned *codes;
        } font;
        struct {
            int objectId;
            int window;
            int packetQuadwords;
            int packet;
        } window;
        struct {
            int shaderId;
            int packetQuadwords;
            int packet;
        } bitmap;
        struct {
            float transform[8];
            unsigned short recordCount;
            unsigned short unknown_0x22;
            void *records;
        } kind2;
        int words[13];
    } data;
};
struct BITMAPCORNER {
    short x, y;
};
struct CALLBACKBYTES {
    char bytes[8];
};
struct PACKEDCALLBACK {
    s64 value;
} __attribute__((packed));
struct GIFSBUFFER {
    u8 unknown_0x0[4];
    char *start;
    u8 unknown_0x8[4];
    char *cursor;
    u8 unknown_0x10[0x20];
};
class CStackFrame {
public:
    CStackFrame();
    ~CStackFrame();
};
#ifdef __mips__
struct VIFSBUFFER { u8 unknown_0x0[0x30]; } __attribute__((aligned(16)));
#else
/* a host's VIFS is 0x38 bytes: the constructor writes all of it */
struct VIFSBUFFER { u8 unknown_0x0[0x40]; } __attribute__((aligned(16)));
#endif

#define MOVIE_CHARACTER_BYTES 0x40
#define KIND2_RECORD_BYTES 0x18
#define SLOTHEAP_TAG_FONT 0x13
#define SLOTHEAP_TAG_KIND2 0x14

#define GIF_REG_AD 0xE                    // the GIF tag's descriptor of a register write
#define BITMAP_PRIM 0x54                  // a textured, blended triangle strip
#define BITMAP_REGISTERS 0x525252521UL    // RGBAQ, then ST and XYZ2 for each of four corners
#define BITMAP_REGISTER_COUNT 9
#define BITMAP_COLOR 0x80808080
#define BITMAP_GIF_QUADWORDS 0x10
#define BITMAP_VIF_QUADWORDS 0x14
#define ALPHA_NORMAL 0x44                 // the source over the destination by the source's alpha
#define ALPHA_WINDOW 0x80000000A8UL       // the source as it is
#define TEST_BITMAP 0x50000               // the depth test, for a depth no less than the buffer's
#define TEST_WINDOW 0x5000F               // the same, and only where the alpha is not 0

enum GsRegister {
    GS_ALPHA_1 = 0x42,
    GS_TEST_1 = 0x47
};

// The VIF's unpack formats.
enum VifUnpack {
    UNPACK_V2_32 = 0x4,
    UNPACK_V3_8 = 0xA,
    UNPACK_V4_32 = 0xC,
    UNPACK_V4_8 = 0xE,
    UNPACK_S_8_MASKED = 0x12,
    UNPACK_V2_16_MASKED = 0x15
};

// Where VU1 takes a batch: the counts, then a header and a color for each primitive in turn, then the vertices.
#define BATCH_COUNTS_ADDRESS 7
#define BATCH_HEADERS_ADDRESS 8
#define BATCH_COLORS_ADDRESS 9
#define BATCH_MAX_QUADWORDS 0xBD
#define MASK_POSITIONS 0x50505050         // x and y from the data, z and w from the row register
#define MASK_VERTEX_BYTES 0x3F3F3F3F      // only w from the data

extern "C" {
void ReadBufferedStreamBytes(BufferedStream *, int, void *);
void *PvAllocSlotheapClearImpl__FP8SLOTHEAP(SLOTHEAP *, int, int);
void *PvAllocStackClearImpl__Fi(ALLOCREQ *);
void LoadMovieDictionary(BLOT *, BufferedStream *, void *, void *, void *);
void *__4GIFS(void *);
void AllocStack__4DMASi(void *, int);
void AddPrimPack__4GIFSiiUl(void *, int, int, u64);
void PackAD__4GIFSll(void *, s64, s64);
void PackRGBA__4GIFSUi(void *, unsigned);
void PackSTQ__4GIFSfff(void *, float, float, float);
void PackXYZ__4GIFSiii(void *, int, int, int);
void EndPrim__4GIFSi(void *, int);
void *__4VIFS(void *);
void AddDmaCnt__4DMAS(void *);
void AddDmaRet__4DMAS(void *);
void EndDmaCnt__4DMAS(void *);
void AddVifUnpack__4VIFS3UPKiPvi(void *, int, int, void *, int);
void AddVifMscal__4VIFSPv(void *, void *);
void AddVifStrow__4VIFSP2QW(void *, void *);
void AddVifStcycl__4VIFSii(void *, int, int);
void UnpackHelper__4VIFS3UPKiiPiPPUi(void *, int, int, int, int *, unsigned **);
void AddVifStmask__4VIFSUi(void *, unsigned);
void DMAS_DetachCopy(void *, SLOTHEAP *, void *, int, void *);
void QueueSwCallback(void *, BLOT *, PMFARG, void *);
extern int D_002C40A4;      // a font's own dictionary is being read
extern char B_003DD490[];
extern char g_2a2e10[];     // zeros
extern const CALLBACKBYTES D_002A8B08; // the pointer to func_002155C0, which builds a bitmap's texture packet
extern char VU1_ENTRY_650[]; // draws a bitmap
extern char VU1_ENTRY_140[]; // draws a batch of a shape's primitives
}

static inline void *PvAllocStackClear(int byteCount)
{
    ALLOCREQ request;
    request.cb = byteCount;
    request.cbAlign = 0x10;
    return PvAllocStackClearImpl__Fi(&request);
}
static inline void StoreTransform(float *transform, ROTATION rotation)
{
    transform[0] = rotation.mat[0][0];
    transform[1] = rotation.mat[0][1];
    transform[2] = rotation.mat[1][0];
    transform[3] = rotation.mat[1][1];
    transform[4] = rotation.mat[2][0];
    transform[5] = rotation.mat[2][1];
}

// Reads one character of a movie's dictionary. A bitmap or a shape ends as the VIF packet that draws it.
void LoadMovieCharacter(BLOT *const blot, BufferedStream *stream, void *owner, int characterCount, char *characters)
{
    CStackFrame stackFrame;
    ROTATION rotation;
    int number = stream->ReadU16();
    MOVIECHARACTER *character = (MOVIECHARACTER *)(characters + number * MOVIE_CHARACTER_BYTES);
    character->number = number;
    character->owner = owner;
    unsigned kind = stream->ReadU32();
    character->kind = kind;
    switch (kind) {
    case 0:
    case 5:
        break;
    case MOVIE_CHARACTER_SPRITE:
        character->data.spriteIndex = stream->ReadU16();
        break;
    case MOVIE_CHARACTER_FONT:
        D_002C40A4 = 1;
        LoadMovieDictionary(blot, stream, owner, &character->data.font.characterCount, &character->data.font.characters);
        character->data.font.codeCount = stream->ReadU32();
        character->data.font.codes = (unsigned *)PvAllocSlotheapClearImpl__FP8SLOTHEAP((SLOTHEAP *)blot->palloc, character->data.font.codeCount << 2, SLOTHEAP_TAG_FONT);
        for (int codeIndex = 0; codeIndex < character->data.font.codeCount; codeIndex++)
            character->data.font.codes[codeIndex] = stream->ReadU32();
        character->data.font.advanceCount = stream->ReadU32();
        character->data.font.advances = (float *)PvAllocSlotheapClearImpl__FP8SLOTHEAP((SLOTHEAP *)blot->palloc, character->data.font.advanceCount << 2, SLOTHEAP_TAG_FONT);
        int i;
        for (i = 0; i < character->data.font.advanceCount; i++)
            character->data.font.advances[i] = stream->ReadFloat();
        D_002C40A4 = 0;
        break;
    case MOVIE_CHARACTER_TEXT: {
        character->data.text.unknown_0x0 = stream->ReadU32();
        character->data.text.color = stream->ReadU32();
        character->data.text.lineHeight = stream->ReadFloat();
        character->data.text.height = stream->ReadFloat();
        character->data.text.width = stream->ReadFloat();
        character->data.text.horizontalJustify = stream->ReadS8();
        int source = stream->ReadS8();
        character->data.text.source = source;
        if (source == TEXT_SOURCE_FUNCTION) goto readId;
        if (source != TEXT_SOURCE_STRING) goto noId;
    readId:
        character->data.text.id = stream->ReadS32();
    noId:
        if (character->data.text.source == TEXT_SOURCE_FUNCTION && character->data.text.id == TEXT_FUNCTION_CENTERED)
            character->data.text.verticalJustify = 1;
        else
            character->data.text.verticalJustify = 0;
        break;
    }
    case 2: {
        ReadBufferedRotation3(stream, (MATRIX3 *)&rotation);
        StoreTransform(character->data.kind2.transform, rotation);
        character->data.kind2.recordCount = stream->ReadU16();
        void *records = PvAllocSlotheapClearImpl__FP8SLOTHEAP((SLOTHEAP *)blot->palloc, character->data.kind2.recordCount * KIND2_RECORD_BYTES, SLOTHEAP_TAG_KIND2);
        character->data.kind2.records = records;
        ReadBufferedStreamBytes(stream, character->data.kind2.recordCount * KIND2_RECORD_BYTES, records);
        break;
    }
    case MOVIE_CHARACTER_WINDOW:
    case MOVIE_CHARACTER_BITMAP: {
        BITMAPCORNER leftTop;
        BITMAPCORNER rightBottom;
        leftTop.x = stream->ReadS16();
        leftTop.y = stream->ReadS16();
        rightBottom.x = stream->ReadS16();
        rightBottom.y = stream->ReadS16();
        int id = stream->ReadS32();
        CStackFrame packetStackFrame;
        GIFSBUFFER gifs;
        __4GIFS(&gifs);
        AllocStack__4DMASi(&gifs, BITMAP_GIF_QUADWORDS);
        AddPrimPack__4GIFSiiUl(&gifs, 0, 1, GIF_REG_AD);
        if (character->kind == MOVIE_CHARACTER_WINDOW) {
            character->data.window.objectId = id;
            character->data.window.window = 0;
            PackAD__4GIFSll(&gifs, GS_TEST_1, TEST_WINDOW);
            PackAD__4GIFSll(&gifs, GS_ALPHA_1, ALPHA_WINDOW);
        } else {
            character->data.bitmap.shaderId = id;
            PackAD__4GIFSll(&gifs, GS_ALPHA_1, ALPHA_NORMAL);
            PackAD__4GIFSll(&gifs, GS_TEST_1, TEST_BITMAP);
        }
        AddPrimPack__4GIFSiiUl(&gifs, BITMAP_PRIM, BITMAP_REGISTER_COUNT, BITMAP_REGISTERS);
        PackRGBA__4GIFSUi(&gifs, BITMAP_COLOR);
        if (character->kind == MOVIE_CHARACTER_WINDOW) {
            PackSTQ__4GIFSfff(&gifs, 0.0f, 0.0f, 0.0f);
            PackXYZ__4GIFSiii(&gifs, leftTop.x, leftTop.y, 0);
            PackSTQ__4GIFSfff(&gifs, 1.0f, 0.0f, 0.0f);
            PackXYZ__4GIFSiii(&gifs, rightBottom.x, leftTop.y, 0);
            PackSTQ__4GIFSfff(&gifs, 0.0f, 1.0f, 0.0f);
            PackXYZ__4GIFSiii(&gifs, leftTop.x, rightBottom.y, 0);
            PackSTQ__4GIFSfff(&gifs, 1.0f, 1.0f, 0.0f);
            PackXYZ__4GIFSiii(&gifs, rightBottom.x, rightBottom.y, 0);
            AddPrimPack__4GIFSiiUl(&gifs, 0, 1, GIF_REG_AD);
            PackAD__4GIFSll(&gifs, GS_ALPHA_1, ALPHA_NORMAL);
            PackAD__4GIFSll(&gifs, GS_TEST_1, TEST_BITMAP);
        } else {
            PackSTQ__4GIFSfff(&gifs, 0.0f, 1.0f, 0.0f);
            PackXYZ__4GIFSiii(&gifs, leftTop.x, leftTop.y, 0);
            PackSTQ__4GIFSfff(&gifs, 1.0f, 1.0f, 0.0f);
            PackXYZ__4GIFSiii(&gifs, rightBottom.x, leftTop.y, 0);
            PackSTQ__4GIFSfff(&gifs, 0.0f, 0.0f, 0.0f);
            PackXYZ__4GIFSiii(&gifs, leftTop.x, rightBottom.y, 0);
            PackSTQ__4GIFSfff(&gifs, 1.0f, 0.0f, 0.0f);
            PackXYZ__4GIFSiii(&gifs, rightBottom.x, rightBottom.y, 0);
        }
        EndPrim__4GIFSi(&gifs, 1);
        VIFSBUFFER bitmapVifs;
        __4VIFS(&bitmapVifs);
        AllocStack__4DMASi(&bitmapVifs, BITMAP_VIF_QUADWORDS);
        AddDmaCnt__4DMAS(&bitmapVifs);
        char *start = gifs.start;
        char *cursor = gifs.cursor;
        AddVifUnpack__4VIFS3UPKiPvi(&bitmapVifs, UNPACK_V4_32, (unsigned)(cursor - start) >> 4, start, 7);
        AddVifMscal__4VIFSPv(&bitmapVifs, VU1_ENTRY_650);
        EndDmaCnt__4DMAS(&bitmapVifs);
        AddDmaRet__4DMAS(&bitmapVifs);
        if (character->kind == MOVIE_CHARACTER_WINDOW) {
            DMAS_DetachCopy(&bitmapVifs, (SLOTHEAP *)blot->palloc, &character->data.window.packetQuadwords, 0, &character->data.window.packet);
        } else {
            DMAS_DetachCopy(&bitmapVifs, (SLOTHEAP *)blot->palloc, &character->data.bitmap.packetQuadwords, 0, &character->data.bitmap.packet);
            QueueSwCallback(B_003DD490, blot, PMF_ARG(D_002A8B08, ((const PACKEDCALLBACK *)&D_002A8B08)->value), character);
        }
        break;
    }
    case MOVIE_CHARACTER_SHAPE: {
        character->data.shape.primitiveCount = stream->ReadU16();
        SHAPEPRIMITIVE *primitives = (SHAPEPRIMITIVE *)PvAllocStackClear(character->data.shape.primitiveCount * sizeof(SHAPEPRIMITIVE));
        SHAPEBATCH *batches = (SHAPEBATCH *)PvAllocStackClear(character->data.shape.primitiveCount * sizeof(SHAPEBATCH));
        int primitiveIndex;
        for (primitiveIndex = 0; primitiveIndex < character->data.shape.primitiveCount; primitiveIndex++) {
            SHAPEPRIMITIVE *primitive = primitives + primitiveIndex;
            primitive->vertexCount = stream->ReadU8();
            primitive->unknown_0x14 = stream->ReadU8();
            primitive->kind = stream->ReadU8();
            primitive->unknown_0x4 = stream->ReadU8();
            primitive->hasVertexBytes = stream->ReadU8();
            primitive->quadwordCount = primitive->vertexCount + 2;
            primitive->positions = (short *)PvAllocStackClear(primitive->vertexCount << 2);
            primitive->vertexBytes = (unsigned char *)PvAllocStackClear(primitive->vertexCount);
            for (int vertexIndex = 0; vertexIndex < primitive->vertexCount; vertexIndex++) {
                short *position = (short *)((char *)primitive->positions + vertexIndex * 4);
                primitive->color = stream->ReadU32();
                primitive->vertexBytes[vertexIndex] = stream->ReadU8();
                position[0] = stream->ReadS16();
                position[1] = stream->ReadS16();
            }
        }
        character->data.shape.batchCount = 0;
        character->data.shape.packetQuadwords = 0;
        character->data.shape.vertexCount = 0;
        primitiveIndex = 0;
        while (primitiveIndex < character->data.shape.primitiveCount) {
            SHAPEBATCH *batch = batches + character->data.shape.batchCount;
            batch->primitiveCount = 0;
            batch->vertexCount = 0;
            batch->quadwordCount = 0;
            batch->first = primitives + primitiveIndex;
            while (primitiveIndex < character->data.shape.primitiveCount && batch->quadwordCount + primitives[primitiveIndex].quadwordCount < BATCH_MAX_QUADWORDS) {
                batch->quadwordCount += primitives[primitiveIndex].quadwordCount;
                batch->vertexCount += primitives[primitiveIndex].vertexCount;
                batch->primitiveCount += 1;
                primitiveIndex++;
                batch->end = primitives + primitiveIndex;
            }
            int primitiveCount = batch->primitiveCount;
            int vertexCount = batch->vertexCount;
            int packetQuadwords = (vertexCount + 1) / 4 + vertexCount / 16 + (primitiveCount * 3 + 3) / 4 + 3;
            character->data.shape.packetQuadwords += packetQuadwords;
            character->data.shape.vertexCount += batch->vertexCount;
            character->data.shape.batchCount += 1;
        }
        VIFSBUFFER vifs;
        __4VIFS(&vifs);
        AllocStack__4DMASi(&vifs, character->data.shape.packetQuadwords << 1);
        AddDmaCnt__4DMAS(&vifs);
        AddVifStrow__4VIFSP2QW(&vifs, g_2a2e10);
        for (i = 0; i < character->data.shape.batchCount; i++) {
            SHAPEBATCH *batch = batches + i;
            int counts[2];
            counts[0] = batch->primitiveCount;
            AddVifUnpack__4VIFS3UPKiPvi(&vifs, UNPACK_V2_32, 1, counts, BATCH_COUNTS_ADDRESS);
            AddVifStcycl__4VIFSii(&vifs, 1, 2);
            unsigned *headers;
            unsigned *colors;
            UnpackHelper__4VIFS3UPKiiPiPPUi(&vifs, UNPACK_V3_8, batch->primitiveCount, BATCH_HEADERS_ADDRESS, 0, &headers);
            UnpackHelper__4VIFS3UPKiiPiPPUi(&vifs, UNPACK_V4_8, batch->primitiveCount, BATCH_COLORS_ADDRESS, 0, &colors);
            int address = batch->primitiveCount * 2 + BATCH_HEADERS_ADDRESS;
            AddVifStcycl__4VIFSii(&vifs, 1, 1);
            int firstVertexAddress = address;
            AddVifStmask__4VIFSUi(&vifs, MASK_POSITIONS);
            int batchPrimitiveIndex = 0;
            for (SHAPEPRIMITIVE *primitive = batch->first; primitive != batch->end; primitive++) {
                ((unsigned char *)headers)[batchPrimitiveIndex * 3] = primitive->kind;
                ((unsigned char *)headers)[batchPrimitiveIndex * 3 + 1] = primitive->vertexCount;
                ((unsigned char *)headers)[batchPrimitiveIndex * 3 + 2] = primitive->unknown_0x14;
                *(COLOR4 *)&colors[batchPrimitiveIndex] = *(COLOR4 *)&primitive->color;
                batchPrimitiveIndex++;
                AddVifUnpack__4VIFS3UPKiPvi(&vifs, UNPACK_V2_16_MASKED, primitive->vertexCount, primitive->positions, address);
                address += primitive->vertexCount;
            }
            AddVifStmask__4VIFSUi(&vifs, MASK_VERTEX_BYTES);
            address = firstVertexAddress;
            for (SHAPEPRIMITIVE *primitive = batch->first; primitive != batch->end; primitive++) {
                if (primitive->hasVertexBytes)
                    AddVifUnpack__4VIFS3UPKiPvi(&vifs, UNPACK_S_8_MASKED, primitive->vertexCount, primitive->vertexBytes, address);
                address += primitive->vertexCount;
            }
            AddVifStmask__4VIFSUi(&vifs, 0);
            AddVifMscal__4VIFSPv(&vifs, VU1_ENTRY_140);
        }
        EndDmaCnt__4DMAS(&vifs);
        AddDmaRet__4DMAS(&vifs);
        DMAS_DetachCopy(&vifs, (SLOTHEAP *)blot->palloc, &character->data.shape.packetQuadwords, 0, &character->data.shape.packet);
        break;
    }
    }
}
