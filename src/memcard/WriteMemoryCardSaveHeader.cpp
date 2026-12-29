// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "memcard.h"
// The memory card's icon.sys image (0x3C4 bytes), as WriteMemoryCardSaveHeader fills it.
struct ICONSYS {
    char magic[4];
    unsigned short reserved1;
    unsigned short titleBreakOffset;
    unsigned int reserved2;
    unsigned int backgroundAlpha;
    int backgroundColor[4][4];
    float lightDirection[3][4];
    float lightColor[3][4];
    float ambientColor[4];
    unsigned short title[34];
    char listIconName[64];
    char copyIconName[64];
    char deleteIconName[64];
    char reserved3[512];
};
extern "C" {
extern "C" void ConvertAsciiToSjis(const unsigned char *src, unsigned short *dest);
char *strcpy(char *destination, const char *source);
int sprintf(char *, const char *, ...);
}
extern "C" int CreateMemoryCardFile(SAVE *save, const char *path, void *buffer, int byteCount);
/* Writes icon.sys, which tells the console's browser how to show the save: its title, background, lights and icon files. */
extern "C" int WriteMemoryCardSaveHeader(SAVE *save, const char *directory, const char *title)
{
    ICONSYS icon;
    char path[SAVE_PATH_SIZE];
    memset(&icon, 0, sizeof(icon));
    strcpy(icon.magic, "PS2D");
    icon.titleBreakOffset = 0x20;
    icon.backgroundAlpha = 0x60;
    icon.backgroundColor[0][0] = 0;
    icon.backgroundColor[0][1] = 0x87;
    icon.backgroundColor[0][2] = 0xFF;
    icon.backgroundColor[1][0] = 0;
    icon.backgroundColor[1][1] = 0x29;
    icon.backgroundColor[1][2] = 0x6F;
    icon.backgroundColor[2][0] = 0;
    icon.backgroundColor[2][1] = 0x29;
    icon.backgroundColor[2][2] = 0x6F;
    icon.backgroundColor[3][0] = 0;
    icon.backgroundColor[3][1] = 0x87;
    icon.backgroundColor[3][2] = 0xFF;
    icon.lightDirection[0][0] = 0.0f;
    icon.lightDirection[0][1] = 0.5f;
    icon.lightDirection[0][2] = -0.5f;
    icon.lightDirection[1][0] = 0.5f;
    icon.lightDirection[1][1] = -0.4f;
    icon.lightDirection[1][2] = 0.1f;
    icon.lightDirection[2][0] = -0.5f;
    icon.lightDirection[2][1] = 0.5f;
    icon.lightDirection[2][2] = 0.5f;
    icon.lightColor[0][0] = 0.14f;
    icon.lightColor[0][1] = 0.03f;
    icon.lightColor[0][2] = 0.48f;
    icon.lightColor[1][0] = 0.33f;
    icon.lightColor[1][1] = 0.0f;
    icon.lightColor[1][2] = 0.33f;
    icon.lightColor[2][0] = 0.14f;
    icon.lightColor[2][1] = 0.14f;
    icon.lightColor[2][2] = 0.38f;
    icon.ambientColor[0] = 0.5f;
    icon.ambientColor[1] = 0.5f;
    icon.ambientColor[2] = 0.5f;
    ConvertAsciiToSjis((const unsigned char *)title, icon.title);
    strcpy(icon.listIconName, "memcard_icon.ico");
    strcpy(icon.copyIconName, "memcard_icon.ico");
    strcpy(icon.deleteIconName, "memcard_icon.ico");
    sprintf(path, "%s/%s", directory, "icon.sys");
    return CreateMemoryCardFile(save, path, &icon, sizeof(icon));
}
