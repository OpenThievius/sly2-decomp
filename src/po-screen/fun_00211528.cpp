#include "sly2.h"
#include "screen.h"
#include "gifs.h"
#include "gifs_api.h"
extern "C" {
void AllocStatic__4DMASiP2QW(DMAS *dmas, s32 quadwordCount, QW *memory);
extern s64 B_002DEBF0;
extern char B_004421B0[];
extern char g_aqwDitherGifs[];
extern char B_00442240[];
extern char B_004424B0[];
extern char B_004424D0[];
extern char B_004424F0[];
extern char B_00442520[];
extern char B_00442560[];
extern char B_004425A0[];
extern s64 g_2dece0;
extern int g_2dedb0;
}
extern "C" void func_00211528(void)
{
    GIFS gifsPrim;
    char *pb = B_004421B0;
    s64 *tag = (s64 *)(pb - 0x10);
    AllocStatic__4DMASiP2QW(&gifsPrim, 7, (QW *)pb);
    tag[0] = 0x8000L << 45;
    tag[1] = 5;
    AddPrimBulk__4GIFSiiiUlPP2QW(&gifsPrim, 0x44, 0, 1, 1, 0);
    tag[2] |= 1;
    AddPrimBulk__4GIFSiiiUlPP2QW(&gifsPrim, 0x84, 0, 1, 1, 0);
    tag[4] |= 1;
    AddPrimBulk__4GIFSiiiUlPP2QW(&gifsPrim, 0x45, 0, 1, 1, 0);
    tag[6] |= 1;
    AddPrimBulk__4GIFSiiiUlPP2QW(&gifsPrim, 0x85, 0, 1, 1, 0);
    tag[8] |= 1;
    AddPrimBulk__4GIFSiiiUlPP2QW(&gifsPrim, 0x42, 0, 1, 1, 0);
    tag[10] |= 1;
    AddPrimBulk__4GIFSiiiUlPP2QW(&gifsPrim, 0x82, 0, 1, 1, 0);
    tag[12] |= 1;

    GIFS gifsStrips;
    AllocStatic__4DMASiP2QW(&gifsStrips, 0x27, (QW *)B_00442240);
    gifsStrips.AddPrimPack(0x46, 1, 0xE);
    gifsStrips.PackAD(0x4A, 1);
    gifsStrips.PackAD(0x42, 0x4A);
    gifsStrips.PackAD(0x47, 0x31001);
    for (int x = 0; x < 0x200; x += 0x20) {
        gifsStrips.PackAD(5, (0x7000 + x * 0x10) | ((s64)GS_FIELD_TOP_SUBPIXELS << 16));
        gifsStrips.PackAD(5, (0x7200 + x * 0x10) | ((s64)GS_FIELD_BOTTOM_SUBPIXELS << 16));
    }
    gifsStrips.PackAD(0x4A, 0);
    gifsStrips.PackAD(0x42, 0x44);
    gifsStrips.PackAD(0x47, 0x50000);
    EndGifPacket(&gifsStrips);

    GIFS gifsZbuf;
    s64 *pframe = (g_2dedb0 & 1) ? &g_2dece0 : &B_002DEBF0;
    s64 frame = *pframe;
    AllocStatic__4DMASiP2QW(&gifsZbuf, 3, (QW *)g_aqwDitherGifs);
    gifsZbuf.AddPrimPack(0, 1, 0xE);
    gifsZbuf.PackAD(0x3F, 0);
    gifsZbuf.PackAD(0x4E, (frame & 0x1FF) | 0x3A000000);
    EndGifPacket(&gifsZbuf);

    GIFS gifsA;
    AllocStatic__4DMASiP2QW(&gifsA, 2, (QW *)B_004424B0);
    gifsA.AddPrimPack(0, 1, 0xE);
    gifsA.PackAD(0x4C, 0);
    EndGifPacket(&gifsA);

    GIFS gifsB;
    AllocStatic__4DMASiP2QW(&gifsB, 2, (QW *)B_004424D0);
    gifsB.AddPrimPack(0, 1, 0xE);
    gifsB.PackAD(0x4C, -1L << 0x38);
    EndGifPacket(&gifsB);

    GIFS gifsC;
    AllocStatic__4DMASiP2QW(&gifsC, 4, (QW *)B_00442560);
    gifsC.AddPrimPack(0, 1, 0xE);
    gifsC.PackAD(0x4A, 0);
    gifsC.PackAD(0x42, 0x44);
    gifsC.PackAD(0x47, 0x50000);
    EndGifPacket(&gifsC);

    GIFS gifsD;
    AllocStatic__4DMASiP2QW(&gifsD, 3, (QW *)B_004425A0);
    gifsD.AddPrimPack(0, 1, 0xE);
    gifsD.PackAD(0x42, 0x44);
    gifsD.PackAD(0x47, 0x74000);
    EndGifPacket(&gifsD);

    GIFS gifsE;
    AllocStatic__4DMASiP2QW(&gifsE, 3, (QW *)B_004424F0);
    gifsE.AddPrimPack(0, 1, 0xE);
    gifsE.PackAD(0x42, 0x4A);
    gifsE.PackAD(0x47, 0x30000);
    EndGifPacket(&gifsE);

    GIFS gifsF;
    AllocStatic__4DMASiP2QW(&gifsF, 4, (QW *)B_00442520);
    gifsF.AddPrimPack(0, 1, 0xE);
    gifsF.PackAD(0x4A, 1);
    gifsF.PackAD(0x42, 0x4A);
    gifsF.PackAD(0x47, 0x31001);
    EndGifPacket(&gifsF);
}
