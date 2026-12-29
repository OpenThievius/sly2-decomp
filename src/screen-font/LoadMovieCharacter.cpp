#include "sly2.h"
#include "bis.h"
#include "pmfarg.h"
#include "blot.h"
#include "alloc.h"
#include "cstackframe.h"
#include "fbsprite.h"
#include "gifs.h"
#include "vifs.h"
#include "cmovietext.h"
struct SLOTHEAP;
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

// TEXT's source
enum TextSource {
    TEXT_SOURCE_STRING,         // a string of the game's table
    TEXT_SOURCE_FUNCTION        // what a function writes (DrawMovieTextCharacter's table)
};
#define TEXT_FUNCTION_CENTERED 0x2F2 // the one function whose text is centered vertically

// A MOVIECHAR (fbsprite.h) with what each kind of character reads.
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

// Where VU1 takes a batch: the counts, then a header and a color for each primitive in turn, then the vertices.
#define BATCH_COUNTS_ADDRESS 7
#define BATCH_HEADERS_ADDRESS 8
#define BATCH_COLORS_ADDRESS 9
#define BATCH_MAX_QUADWORDS 0xBD
#define MASK_POSITIONS 0x50505050         // x and y from the data, z and w from the row register
#define MASK_VERTEX_BYTES 0x3F3F3F3F      // only w from the data

extern "C" {
void ReadBufferedStreamBytes(BufferedStream *, int, void *);
struct ALLOCATOR;
void *PvAllocSlotheapClearImpl__FP8SLOTHEAP(ALLOCATOR *heap, int size, int extra);
void *AllocateZeroedBackMemory(ALLOCREQ *);
void LoadMovieDictionary(BLOT *blot, BufferedStream *stream, void *owner, int *count, void **characters);
void AllocateTempPacketBuffer(DMAS *, int);
void PackSTQ__4GIFSfff(GIFS *, float, float, float);
void AddGifXyzEntry(GIFS *gifs, int x, int y, s64 z);
void AddDmaRet__4DMAS(DMAS *);
struct VifStrowData;
void WriteVifStrow(VIFS *vifs, VifStrowData *row);
void DMAS_DetachCopy(DMAS *dmas, void *allocator, int *quadwordCount, void **quadwords, void **copy);
void QueueSwCallback(void *, BLOT *, PMFARG, void *);
extern int g_fLoadingFontDictionary;      // a font's own dictionary is being read
extern char g_sw[];
extern char g_2a2e10[];     // zeros
extern const CALLBACKBYTES g_pmfBuildBitmapTexturePacket; // the pointer to BuildBitmapTexturePacket, which builds a bitmap's texture packet
extern char VU1_ENTRY_650[]; // draws a bitmap
extern char VU1_ENTRY_140[]; // draws a batch of a shape's primitives
}

static inline void *PvAllocStackClear(int byteCount)
{
    ALLOCREQ request;
    request.cb = byteCount;
    request.cbAlign = 0x10;
    return AllocateZeroedBackMemory(&request);
}

// Reads one character of a movie's dictionary. A bitmap or a shape ends as the VIF packet that draws it.
extern "C" void LoadMovieCharacter(BLOT *const blot, BufferedStream *stream, void *owner, int characterCount, char *characters)
{
    CStackFrame stackFrame;
    SPRITEROTATION rotation;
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
        g_fLoadingFontDictionary = 1;
        LoadMovieDictionary(blot, stream, owner, &character->data.font.characterCount, (void **)&character->data.font.characters);
        character->data.font.codeCount = stream->ReadU32();
        character->data.font.codes = (unsigned *)PvAllocSlotheapClearImpl__FP8SLOTHEAP((ALLOCATOR *)blot->palloc, character->data.font.codeCount << 2, SLOTHEAP_TAG_FONT);
        for (int codeIndex = 0; codeIndex < character->data.font.codeCount; codeIndex++)
            character->data.font.codes[codeIndex] = stream->ReadU32();
        character->data.font.advanceCount = stream->ReadU32();
        character->data.font.advances = (float *)PvAllocSlotheapClearImpl__FP8SLOTHEAP((ALLOCATOR *)blot->palloc, character->data.font.advanceCount << 2, SLOTHEAP_TAG_FONT);
        int index;
        for (index = 0; index < character->data.font.advanceCount; index++)
            character->data.font.advances[index] = stream->ReadFloat();
        g_fLoadingFontDictionary = 0;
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
        // both sources have an id
        if (source == TEXT_SOURCE_FUNCTION)
            character->data.text.id = stream->ReadS32();
        else if (source == TEXT_SOURCE_STRING)
            character->data.text.id = stream->ReadS32();
        if (character->data.text.source == TEXT_SOURCE_FUNCTION && character->data.text.id == TEXT_FUNCTION_CENTERED)
            character->data.text.verticalJustify = TEXT_JUSTIFY_CENTER;
        else
            character->data.text.verticalJustify = 0;
        break;
    }
    case 2: {
        ReadBufferedRotation3(stream, (MATRIX3 *)&rotation);
        StoreAffine(character->data.kind2.transform, rotation);
        character->data.kind2.recordCount = stream->ReadU16();
        void *records = PvAllocSlotheapClearImpl__FP8SLOTHEAP((ALLOCATOR *)blot->palloc, character->data.kind2.recordCount * KIND2_RECORD_BYTES, SLOTHEAP_TAG_KIND2);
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
        GIFS gifs;
        AllocateTempPacketBuffer(&gifs, BITMAP_GIF_QUADWORDS);
        gifs.AddPrimPack(0, 1, GIF_REG_AD);
        if (character->kind == MOVIE_CHARACTER_WINDOW) {
            character->data.window.objectId = id;
            character->data.window.window = 0;
            gifs.PackAD(GS_TEST_1, TEST_WINDOW);
            gifs.PackAD(GS_ALPHA_1, ALPHA_WINDOW);
        } else {
            character->data.bitmap.shaderId = id;
            gifs.PackAD(GS_ALPHA_1, ALPHA_NORMAL);
            gifs.PackAD(GS_TEST_1, TEST_BITMAP);
        }
        gifs.AddPrimPack(BITMAP_PRIM, BITMAP_REGISTER_COUNT, BITMAP_REGISTERS);
        gifs.PackRGBA(BITMAP_COLOR);
        if (character->kind == MOVIE_CHARACTER_WINDOW) {
            PackSTQ__4GIFSfff(&gifs, 0.0f, 0.0f, 0.0f);
            AddGifXyzEntry(&gifs, leftTop.x, leftTop.y, 0);
            PackSTQ__4GIFSfff(&gifs, 1.0f, 0.0f, 0.0f);
            AddGifXyzEntry(&gifs, rightBottom.x, leftTop.y, 0);
            PackSTQ__4GIFSfff(&gifs, 0.0f, 1.0f, 0.0f);
            AddGifXyzEntry(&gifs, leftTop.x, rightBottom.y, 0);
            PackSTQ__4GIFSfff(&gifs, 1.0f, 1.0f, 0.0f);
            AddGifXyzEntry(&gifs, rightBottom.x, rightBottom.y, 0);
            gifs.AddPrimPack(0, 1, GIF_REG_AD);
            gifs.PackAD(GS_ALPHA_1, ALPHA_NORMAL);
            gifs.PackAD(GS_TEST_1, TEST_BITMAP);
        } else {
            PackSTQ__4GIFSfff(&gifs, 0.0f, 1.0f, 0.0f);
            AddGifXyzEntry(&gifs, leftTop.x, leftTop.y, 0);
            PackSTQ__4GIFSfff(&gifs, 1.0f, 1.0f, 0.0f);
            AddGifXyzEntry(&gifs, rightBottom.x, leftTop.y, 0);
            PackSTQ__4GIFSfff(&gifs, 0.0f, 0.0f, 0.0f);
            AddGifXyzEntry(&gifs, leftTop.x, rightBottom.y, 0);
            PackSTQ__4GIFSfff(&gifs, 1.0f, 0.0f, 0.0f);
            AddGifXyzEntry(&gifs, rightBottom.x, rightBottom.y, 0);
        }
        gifs.EndPrim(1);
        VIFS bitmapVifs;
        AllocateTempPacketBuffer(&bitmapVifs, BITMAP_VIF_QUADWORDS);
        bitmapVifs.AddDmaCnt();
        u8 *start = gifs.pbBase;
        u8 *cursor = gifs.pbCur;
        bitmapVifs.AddVifUnpack(UPK_V4_32, (unsigned)(cursor - start) >> 4, start, 7);
        bitmapVifs.AddVifMscal(VU1_ENTRY_650);
        bitmapVifs.EndDmaCnt();
        AddDmaRet__4DMAS(&bitmapVifs);
        if (character->kind == MOVIE_CHARACTER_WINDOW) {
            DMAS_DetachCopy(&bitmapVifs, (SLOTHEAP *)blot->palloc, &character->data.window.packetQuadwords, 0, (void **)&character->data.window.packet);
        } else {
            DMAS_DetachCopy(&bitmapVifs, (SLOTHEAP *)blot->palloc, &character->data.bitmap.packetQuadwords, 0, (void **)&character->data.bitmap.packet);
            QueueSwCallback(g_sw, blot, PMF_ARG(g_pmfBuildBitmapTexturePacket, ((const PACKEDCALLBACK *)&g_pmfBuildBitmapTexturePacket)->value), character);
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
                short *position = &primitive->positions[vertexIndex * 2];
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
        VIFS vifs;
        AllocateTempPacketBuffer(&vifs, character->data.shape.packetQuadwords << 1);
        vifs.AddDmaCnt();
        WriteVifStrow(&vifs, (VifStrowData *)g_2a2e10);
        for (index = 0; index < character->data.shape.batchCount; index++) {
            SHAPEBATCH *batch = batches + index;
            int counts[2];
            counts[0] = batch->primitiveCount;
            vifs.AddVifUnpack(UPK_V2_32, 1, counts, BATCH_COUNTS_ADDRESS);
            vifs.AddVifStcycl(1, 2);
            unsigned *headers;
            unsigned *colors;
            vifs.UnpackHelper(UPK_V3_8, batch->primitiveCount, BATCH_HEADERS_ADDRESS, 0, &headers);
            vifs.UnpackHelper(UPK_V4_8, batch->primitiveCount, BATCH_COLORS_ADDRESS, 0, &colors);
            int address = batch->primitiveCount * 2 + BATCH_HEADERS_ADDRESS;
            vifs.AddVifStcycl(1, 1);
            int firstVertexAddress = address;
            vifs.AddVifStmask(MASK_POSITIONS);
            int batchPrimitiveIndex = 0;
            for (SHAPEPRIMITIVE *primitive = batch->first; primitive != batch->end; primitive++) {
                ((unsigned char *)headers)[batchPrimitiveIndex * 3] = primitive->kind;
                ((unsigned char *)headers)[batchPrimitiveIndex * 3 + 1] = primitive->vertexCount;
                ((unsigned char *)headers)[batchPrimitiveIndex * 3 + 2] = primitive->unknown_0x14;
                *(RGBA *)&colors[batchPrimitiveIndex] = *(RGBA *)&primitive->color;
                batchPrimitiveIndex++;
                vifs.AddVifUnpack(UPK_V2_16_MASKED, primitive->vertexCount, primitive->positions, address);
                address += primitive->vertexCount;
            }
            vifs.AddVifStmask(MASK_VERTEX_BYTES);
            address = firstVertexAddress;
            for (SHAPEPRIMITIVE *primitive = batch->first; primitive != batch->end; primitive++) {
                if (primitive->hasVertexBytes)
                    vifs.AddVifUnpack(UPK_S_8_MASKED, primitive->vertexCount, primitive->vertexBytes, address);
                address += primitive->vertexCount;
            }
            vifs.AddVifStmask(0);
            vifs.AddVifMscal(VU1_ENTRY_140);
        }
        vifs.EndDmaCnt();
        AddDmaRet__4DMAS(&vifs);
        DMAS_DetachCopy(&vifs, (SLOTHEAP *)blot->palloc, &character->data.shape.packetQuadwords, 0, (void **)&character->data.shape.packet);
        break;
    }
    }
}
