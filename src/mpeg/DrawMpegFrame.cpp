// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "cmpeg.h"
#include "gifs.h"
#include "screen.h"
#include "gifs_api.h"
#include "ctextbox.h"
#include "rgba.h"
struct CFont;
/* RGBA with the constructors this file uses */
struct PACKEDRGBA : RGBA {
    PACKEDRGBA() {}
    PACKEDRGBA(unsigned int rgba) { *(unsigned int *)this = rgba; }
};
struct CRichText { u8 unknown_0x0[0x170]; };
struct SUBTITLE { int unknown_0x0; int stringId; };
extern "C" {
struct DMAS;
void AllocStatic__4DMASiP2QW(DMAS *dmas, s32 quadwordCount, QW *memory);
struct DMAS;
void AddDmaCnt__4DMAS(DMAS *dmas);
struct DMAS;
void AddDmaEndTag(DMAS *dmas);
struct DMAS;
void DetachPacketBuffer(DMAS *dmas, u32 *quadwordCount, QW **quadwords);
void AddPrimPack__4GIFSiiUl(GIFS *, int, int, u64);
void EndGifPacket(GIFS *);
void PackAD__4GIFSll(GIFS *, s64, s64);
void PushScaling__5CFontff(CFont *, float, float);
void PopFontScale(struct CFONT *font);
CRichText *__9CRichTextPcP5CFont(CRichText *richText, unsigned char *text, CFONT *font);
char *PchzFromStringTable(struct STRINGTABLE *table, s32 id);
float MeasureTextHeight(CRichText *, float);
float DxMaxLine__9CRichText(CRichText *);
void CTextBox_SetTextColor(void *ptextbox, void *prgba);
void FillScreenRect__FP4RGBAP4GIFSffff(PACKEDRGBA, GIFS *, float, float, float, float);
void DrawAlignedText(CRichText *, CTextBox *, CTextBox *, GIFS *);
extern CFont *B_002DE760;
extern char B_003E1C20[];
}

/* the subtitle's text box, set up as it is made */
struct SUBTITLEBOX : CTextBox {
    SUBTITLEBOX(float left, float top, float boxWidth, float boxHeight, unsigned int packedColor)
    {
        CTextBox_SetPos(this, left, top);
        CTextBox_SetSize(this, boxWidth, boxHeight);
        PACKEDRGBA textColor(packedColor);
        CTextBox_SetTextColor(this, &textColor);
        CTextBox_SetHorizontalJust(this, 0);
        CTextBox_SetVerticalJust(this, 0);
    }
};

/* a PRIM value: the primitive type and its flags */
enum {
    GS_PRIM_SPRITE = 6,
    GS_PRIM_TEXTURED = 0x10,
    GS_PRIM_UV = 0x100
};

/* the GS registers, by the number an A+D write names them with */
enum {
    GS_TEX0_1 = 0x06,
    GS_CLAMP_1 = 0x08,
    GS_TEX1_1 = 0x14,
    GS_ALPHA_1 = 0x42,
    GS_TEST_1 = 0x47,
    GS_FINISH = 0x61
};

/* a GIF tag's register descriptors */
enum {
    GIF_REG_AD = 0xE
};

#define GIF_REGS_UV_XYZF2_TWICE 0x4343
#define PACKET_QUADWORDS 0x200
/* where the parts of the movie buffer (CMpeg::pbBuffer) are */
#define MOVIE_BUFFER_DRAW_PACKET 0x41BC00
#define MOVIE_BUFFER_SUBTITLE_PACKET 0x41DC00

extern "C" {
/* Builds the packet that draws the picture over the whole display and, with a subtitle, a second one for its text on a dark box. */
void DrawMpegFrame(CMpeg *mpeg)
{
    GIFS gifs;
    AllocStatic__4DMASiP2QW(&gifs, PACKET_QUADWORDS, (QW *)(mpeg->pbBuffer + MOVIE_BUFFER_DRAW_PACKET));
    AddDmaCnt__4DMAS(&gifs);
    AddPrimPack__4GIFSiiUl(&gifs, GS_PRIM_SPRITE, 1, GIF_REG_AD);
    PackAD__4GIFSll(&gifs, GS_TEX0_1, ((0xAA80L << 18) | 0xC600) << 2); /* block 0x1800, 768 wide, 1024 by 1024, the texture color alone */
    PackAD__4GIFSll(&gifs, GS_TEX1_1, 0x61); /* linear filtering */
    PackAD__4GIFSll(&gifs, GS_CLAMP_1, 5);
    PackAD__4GIFSll(&gifs, GS_ALPHA_1, 0x44);
    PackAD__4GIFSll(&gifs, GS_TEST_1, 0x31001);
    AddPrimPack__4GIFSiiUl(&gifs, GS_PRIM_UV | GS_PRIM_TEXTURED | GS_PRIM_SPRITE, 4, GIF_REGS_UV_XYZF2_TWICE);
    AddGifUvEntry(&gifs, 8, 8);
    PackXYZF__4GIFSiiii(&gifs, 0x7000, GS_FIELD_TOP_SUBPIXELS, 0, 0);
    AddGifUvEntry(&gifs, (mpeg->uFrame << 4) | 8, (mpeg->vFrame << 4) | 8);
    PackXYZF__4GIFSiiii(&gifs, 0x9000, GS_FIELD_BOTTOM_SUBPIXELS, 0, 0);
    AddPrimPack__4GIFSiiUl(&gifs, 0, 1, GIF_REG_AD);
    PackAD__4GIFSll(&gifs, GS_FINISH, 0);
    EndGifPacket(&gifs);
    AddDmaEndTag(&gifs);
    DetachPacketBuffer(&gifs, 0, 0);
    if (mpeg->psubtitle != 0) {
        AllocStatic__4DMASiP2QW(&gifs, PACKET_QUADWORDS, (QW *)(mpeg->pbBuffer + MOVIE_BUFFER_SUBTITLE_PACKET));
        AddDmaCnt__4DMAS(&gifs);
        PushScaling__5CFontff(B_002DE760, 0.8f, 0.8f);
        CRichText richText;
        __9CRichTextPcP5CFont(&richText, (unsigned char *)(PchzFromStringTable((STRINGTABLE *)B_003E1C20, mpeg->psubtitle->stringId)), (CFONT *)B_002DE760);
        float textHeight = MeasureTextHeight(&richText, 320.0f);
        float textWidth = DxMaxLine__9CRichText(&richText);
        SUBTITLEBOX textBox(SCREEN_CENTER_X - textWidth * 0.5f, SCREEN_HEIGHT - 16.0f - textHeight, textWidth, textHeight, 0xFFC0C0C0);
        CTextBox *ptextBox = &textBox;
        ptextBox->justH = 1;
        {
            PACKEDRGBA backgroundColor(0x80000000);
            FillScreenRect__FP4RGBAP4GIFSffff(backgroundColor, &gifs, textBox.x, textBox.y, textBox.x + textBox.dx, textBox.y + textBox.dy);
        }
        DrawAlignedText(&richText, ptextBox, 0, &gifs);
        PopFontScale((CFONT *)B_002DE760);
        AddPrimPack__4GIFSiiUl(&gifs, 0, 1, GIF_REG_AD);
        PackAD__4GIFSll(&gifs, GS_FINISH, 0);
        EndGifPacket(&gifs);
        AddDmaEndTag(&gifs);
        DetachPacketBuffer(&gifs, 0, 0);
    }
}
}
