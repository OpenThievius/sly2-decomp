// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "dmachans.h"
#include "gifs.h"
#include "sly2.h"
void BuildImageGifs(int block, int bufferWidth, int pixelFormat, int width, int height, int quadwordCount, GIFS *gifs);
extern SW g_sw;
struct CLR {
    int rgba;
    CLR() {}
    CLR(int value) : rgba(value) {}
    void Set(int value) { rgba = value; }
};
// steer-ok: a helper call keeps fold from re-associating scaled * (alpha * 128) into (scaled * 128) * alpha, as retail's operand order shows
static inline int ScaleAlpha(float scale, float alpha) { return (int)(scale * alpha); }
extern "C" {
struct DMAS;
void AllocStatic__4DMASiP2QW(DMAS *dmas, s32 quadwordCount, QW *memory);
void AddDmaCnt__4DMAS(DMAS *dmas);
void AddDmaRefs__4DMASiP2QW(DMAS *dmas, int quadwordCount, QW *data);
void AddPrimPack__4GIFSiiUl(GIFS *, int, int, u64);
void PackAD__4GIFSll(GIFS *, s64, s64);
void EndGifPacket(GIFS *);
void AddDmaEndTag(DMAS *dmas);
void DetachPacketBuffer(DMAS *dmas, u32 *quadwordCount, QW **quadwords);

void ConvertHsv255ToRgb255(QW *userHsv, float *userRgb);
struct DMACHANNEL;
void SendGsPacketAndWait(DMACHANNEL *channel, QW *packet);
s64 AllocZpr(int, int);
extern int D_002C3680[];
void UploadSwClut(SW *self, int arg1)
{
    if (arg1 != 0 || (self->gs & (0xFFFCUL << 35))) {
        float alpha[3];
        CLR colors[3];
        VECTOR rgb;
        for (int color = 0; color < 3; color++) {
            ConvertHsv255ToRgb255((QW *)(&((VECTOR *)&g_sw.ahsvClut)[color]), (float *)&rgb);
            colors[color].Set((int)rgb.x | ((int)rgb.y << 8) | ((int)rgb.z << 16));
            alpha[color] = ((float *)((VECTOR *)&g_sw.ahsvClut))[color - 3] * 0.003921569f;
        }
        CLR palette[0x100];
        CLR *out = palette;
        int count = 0;
        int limit = 0;
        do {
            int step = 0;
            do {
                for (int lane = 0; lane < 8; lane++) {
                    int index = count & 0x7F;
                    index -= 1;
                    if (index < 0) index = 0;
                    float level = (float)index * 0.007936508f;
                    float scaled = level > 0.0f ? level : 0.0f;
                    switch (count & 0x81) {
                    case 0x81:
                        *out++ = CLR(colors[2].rgba | (ScaleAlpha(scaled, alpha[2] * 128.0f) << 24));
                        break;
                    case 0x80:
                        *out++ = CLR(colors[0].rgba | (ScaleAlpha(scaled, alpha[0] * 128.0f) << 24));
                        break;
                    case 1:
                        *out++ = CLR(colors[1].rgba | (ScaleAlpha(scaled, alpha[1] * 128.0f) << 24));
                        break;
                    case 0:
                        out++->Set(0);
                        break;
                    }
                    count++;
                }
                count += D_002C3680[step];
                step++;
            } while (step < 4);
            limit += 0x20;
        } while (limit < 0x100);
        if (arg1 != 0)
            self->gs = (AllocZpr(arg1, 4) << 37) | (((0x8000UL << 37) | 0xD800) << 9);
        GIFS gifs;
        QW buffer[0x80];
        QW *handle;
        AllocStatic__4DMASiP2QW(&gifs, 0x80, buffer);
        AddDmaCnt__4DMAS(&gifs);
        BuildImageGifs((int)((self->gs >> 37) & 0x3FFF), 1, 0, 0x10, 0x10, 0x40, &gifs);
        AddDmaRefs__4DMASiP2QW(&gifs, 0x40, (QW *)palette);
        AddPrimPack__4GIFSiiUl(&gifs, 0, 1, 0xE);
        PackAD__4GIFSll(&gifs, 0x3F, 0);
        PackAD__4GIFSll(&gifs, 0x61, 0);
        EndGifPacket(&gifs);
        AddDmaEndTag(&gifs);
        DetachPacketBuffer(&gifs, 0, &handle);
        SendGsPacketAndWait(g_2de598, (QW *)handle);
    }
}
}
