/* SPDX-License-Identifier: GPL-3.0-or-later */
extern "C" {
struct SifDmaEntry {
    int source;
    int destination;
    int size;
    int mode;
};
void func_0023B170(void *, int);
int isceSifSetDma(SifDmaEntry *, int);
int sceSifSetDma(SifDmaEntry *, int);
extern int B_0044EDE0;
int func_0023AE70(int argument0, int flags, unsigned char *packet, int size, int argument4, int argument5, int argument6) {
    SifDmaEntry dma[2];
    int count;
    if ((unsigned int)(size - 0x10) >= 0x61) {
        return 0;
    }
    count = 0;
    if (argument6 > 0) {
        dma[0].source = argument4;
        *(int *)(packet + 4) = dma[0].destination = argument5;
        count = 1;
        *(int *)packet = packet[0] | (argument6 << 8);
        dma[0].size = argument6;
        dma[0].mode = 0;
        if (flags & 4) {
            func_0023B170((void *)argument4, argument6);
        }
    } else {
        *(int *)(packet + 4) = 0;
        *(int *)packet = packet[0];
    }
    dma[count].source = (int)packet;
    dma[count].destination = B_0044EDE0;
    dma[count].size = size;
    *(int *)(packet + 8) = argument0;
    packet[0] = (unsigned char)size;
    dma[count].mode = 0x44;
    count++;
    func_0023B170(packet, size);
    if (flags & 1) {
        return isceSifSetDma(dma, count);
    }
    return sceSifSetDma(dma, count);
}
}
