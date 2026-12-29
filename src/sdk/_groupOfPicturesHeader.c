#include "mpeg.h"
int GetIpuBits(MPEGDEC *, int);
void _extensionAndUserData(MPEGDEC *);
void _groupOfPicturesHeader(MPEGDEC *self) {
    self->field_0xFC = 0;
    self->newGop = 1;
    self->gopBase = self->maxPictureIndex + 1;
    GetIpuBits(self, 1);
    GetIpuBits(self, 5);
    GetIpuBits(self, 6);
    GetIpuBits(self, 1);
    GetIpuBits(self, 6);
    GetIpuBits(self, 6);
    self->field_0x1B4 = GetIpuBits(self, 1);
    self->field_0x1B8 = GetIpuBits(self, 1);
    _extensionAndUserData(self);
}
