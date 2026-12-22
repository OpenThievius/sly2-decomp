// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"

/* one transfer of sceSifSetDma */
struct SIFDMA {
    void *src;
    char *dst;
    int size;
    int attr;
};

/* an IOP module kept in memory: its image, and the arguments sceSifLoadModule passes on */
struct IOPMODULE {
    /* 0x0 */ int cb;
    /* 0x4 */ char *pb;
    /* 0x8 */ int cbArgs;
    /* 0xC */ int args;
    u8 unknown_0x10[0x4];
};

extern "C" {
extern int B_002E2058;
extern IOPMODULE *D_004E5D80;
extern IOPMODULE *D_004E5E38;
extern char RO_STR_002A6A48[];
void CdPath__FPcT0i(char *, char *, int);
int FCdCompleted__Fi(int);
int FValidCdMmode__Fv(void);
void SetCdMmode__Fv(void);
void FlushCache(int);
int func_00238BD0(void);
char *func_00238C58(int);
void func_00238D40(char *);
int func_002425F0(int);
void sceCdInit(int);
int sceFsReset(void);
void sceSifInitRpc(int);
int sceSifLoadFileReset(void);
int sceSifLoadModule(char *, int, int);
int sceSifRebootIop(const char *);
unsigned int sceSifSetDma(SIFDMA *, int);
int sceSifSyncIop(void);
}

static inline int Min(int first, int second) { return first < second ? first : second; }

/* Start the IOP: reboot it from the disc's image (unless B_002E2058 is set), then copy each module of the table to a buffer in IOP
   memory (as large as the largest module), at most 0xFFFC0 bytes a transfer, and load it from there */
extern "C" void func_001A7630(void)
{
    sceSifInitRpc(0);
    sceSifLoadFileReset();
    sceCdInit(0);
    if (!FValidCdMmode__Fv()) {
        for (;;) {
        }
    }
    SetCdMmode__Fv();
    sceFsReset();
    if (B_002E2058 == 0) {
        char achPath[0x100];
        CdPath__FPcT0i(achPath, RO_STR_002A6A48, 1);
        while (!sceSifRebootIop(achPath)) {
        }
        while (!sceSifSyncIop()) {
        }
        sceSifInitRpc(0);
        sceSifLoadFileReset();
        sceCdInit(0);
        if (!FValidCdMmode__Fv()) {
            for (;;) {
            }
        }
        SetCdMmode__Fv();
        sceFsReset();
    }
    func_002425F0(0);
    FCdCompleted__Fi(1);
    func_00238BD0();

    int cbMax = 0;
    for (IOPMODULE *pmodule = D_004E5D80; pmodule < D_004E5E38; pmodule++)
        cbMax = pmodule->cb >= cbMax ? pmodule->cb : cbMax;
    char *pbIop = func_00238C58(cbMax);

    IOPMODULE *pmodule = D_004E5D80;
    while (pmodule < D_004E5E38) {
        int cbLeft = pmodule->cb;
        int ib = 0;
        while (cbLeft != 0) {
            SIFDMA dma;
            int cb = Min(cbLeft, 0xFFFC0);
            dma.src = pmodule->pb + ib;
            dma.dst = pbIop + ib;
            dma.size = cb;
            dma.attr = 0;
            FlushCache(0);
            while (sceSifSetDma(&dma, 1) == 0) {
            }
            cbLeft -= cb;
            ib += cb;
        }
        while (sceSifLoadModule(pbIop, pmodule->cbArgs, pmodule->args) < 0) {
        }
        pmodule++;
    }
    func_00238D40(pbIop);
}
