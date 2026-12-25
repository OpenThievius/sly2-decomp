// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "cmpeg.h"
#include "gifs.h"
struct CFont;
struct RGBA {
    unsigned char r, g, b, a;
    RGBA() {}
    RGBA(unsigned int rgba) { *(unsigned int *)this = rgba; }
};
struct CRichText { u8 unknown_0x0[0x170]; };
struct CTextBox;
struct SUBTITLE { int unknown_0x0; int stringId; };
extern "C" {
void AllocStatic__4DMASiP2QW(GIFS *, int, QW *);
void AddDmaCnt__4DMAS(GIFS *);
void AddDmaEnd__4DMAS(GIFS *);
void Detach__4DMASPiPP2QW(GIFS *, int *, QW **);
void AddPrimPack__4GIFSiiUl(GIFS *, int, int, u64);
void AddPrimEnd__4GIFS(GIFS *);
void PackAD__4GIFSll(GIFS *, s64, s64);
void PackUV__4GIFSii(GIFS *, int, int);
void PackXYZF__4GIFSiiii(GIFS *, int, int, int, int);
void PushScaling__5CFontff(CFont *, float, float);
void PopScaling__5CFont(CFont *);
CRichText *__9CRichTextPcP5CFont(CRichText *, char *, CFont *);
char *PchzFromStringTable(void *, int);
float CRichText_DyWrap(CRichText *, float);
float DxMaxLine__9CRichText(CRichText *);
void CTextBox_SetPos(CTextBox *, float, float);
void CTextBox_SetSize(CTextBox *, float, float);
void CTextBox_SetTextColor(CTextBox *, RGBA *);
void CTextBox_SetHorizontalJust(CTextBox *, int);
void CTextBox_SetVerticalJust(CTextBox *, int);
void FillScreenRect__FP4RGBAP4GIFSffff(RGBA, GIFS *, float, float, float, float);
void Draw__9CRichTextP8CTextBoxT1P4GIFS(CRichText *, CTextBox *, CTextBox *, GIFS *);
extern CFont *B_002DE760;
extern char B_003E1C20[];
}

// Retail never keeps the text box's address in a register while it is set up: every setter call rebuilds
// `addiu $a0, $sp, 0x1A0`, the text colour 0xFFC0C0C0 is loaded into $s0 before PushScaling and stored to a
// stack temporary only after SetSize. That is an inlined constructor: its `this` and its own frame (the
// colour at offset 0) are substituted by sp-relative addresses, and its colour parameter goes through a
// register that the scheduler hoists across the calls. A plain sequence of calls on a local keeps the
// address in a callee-saved register instead (score 33).
struct CTextBox {
    float x;
    float y;
    float width;
    float height;
    RGBA rgba;
    int horizontalJustification;
    int verticalJustification;
    CTextBox(float left, float top, float boxWidth, float boxHeight, unsigned int packedColor)
    {
        CTextBox_SetPos(this, left, top);
        CTextBox_SetSize(this, boxWidth, boxHeight);
        RGBA textColor(packedColor);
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
// Builds the packet that draws the picture over the whole display and, with a subtitle, a second one for its text on a dark box.
//
// The subtitle box: `textBoxPointer` is a separate pointer because retail computes $s0 = sp+0x1A0 only after the
// constructor and uses it for the justification store and Draw, while FillScreenRect reads the box from
// the stack directly. The background colour is a scoped local (its slot 0x1C0 is the constructor's freed
// one) copied for the by-value argument (lwl/lwr to 0x1D0). __4GIFS returns `this` (its disassembly):
// declaring it void moves the first load from $v1 to $v0.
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
    PackUV__4GIFSii(&gifs, 8, 8);
    PackXYZF__4GIFSiiii(&gifs, 0x7000, 0x7900, 0, 0);
    PackUV__4GIFSii(&gifs, (mpeg->uFrame << 4) | 8, (mpeg->vFrame << 4) | 8);
    PackXYZF__4GIFSiiii(&gifs, 0x9000, 0x8700, 0, 0);
    AddPrimPack__4GIFSiiUl(&gifs, 0, 1, GIF_REG_AD);
    PackAD__4GIFSll(&gifs, GS_FINISH, 0);
    AddPrimEnd__4GIFS(&gifs);
    AddDmaEnd__4DMAS(&gifs);
    Detach__4DMASPiPP2QW(&gifs, 0, 0);
    if (mpeg->psubtitle != 0) {
        AllocStatic__4DMASiP2QW(&gifs, PACKET_QUADWORDS, (QW *)(mpeg->pbBuffer + MOVIE_BUFFER_SUBTITLE_PACKET));
        AddDmaCnt__4DMAS(&gifs);
        PushScaling__5CFontff(B_002DE760, 0.8f, 0.8f);
        CRichText richText;
        __9CRichTextPcP5CFont(&richText, PchzFromStringTable(B_003E1C20, mpeg->psubtitle->stringId), B_002DE760);
        float textHeight = CRichText_DyWrap(&richText, 320.0f);
        float textWidth = DxMaxLine__9CRichText(&richText);
        CTextBox textBox(320.0f - textWidth * 0.5f, 476.80002f - textHeight, textWidth, textHeight, 0xFFC0C0C0);
        CTextBox *textBoxPointer = &textBox;
        textBoxPointer->horizontalJustification = 1;
        {
            RGBA backgroundColor(0x80000000);
            FillScreenRect__FP4RGBAP4GIFSffff(backgroundColor, &gifs, textBox.x, textBox.y, textBox.x + textBox.width, textBox.y + textBox.height);
        }
        Draw__9CRichTextP8CTextBoxT1P4GIFS(&richText, textBoxPointer, 0, &gifs);
        PopScaling__5CFont(B_002DE760);
        AddPrimPack__4GIFSiiUl(&gifs, 0, 1, GIF_REG_AD);
        PackAD__4GIFSll(&gifs, GS_FINISH, 0);
        AddPrimEnd__4GIFS(&gifs);
        AddDmaEnd__4DMAS(&gifs);
        Detach__4DMASPiPP2QW(&gifs, 0, 0);
    }
}
}
