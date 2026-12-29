/* SPDX-License-Identifier: GPL-3.0-or-later */
extern volatile int g_cdFuncCurrent; // volatile-ok: CD state shared with the interrupt

typedef struct CdReply {
    int countA;
    int countB;
    unsigned char *destinationA;
    unsigned char *destinationB;
    unsigned char dataA[0x40];
    unsigned char dataB[0x40];
} CdReply;

extern void _sceCd_cd_callback(int *cause);

void CopyCdReadReply(CdReply *reply)
{
    CdReply *uncached = (CdReply *)((unsigned int)reply | 0x20000000);
    int index;

    if (uncached->countA > 0) {
        unsigned char *cachedDestination = uncached->destinationA;
        unsigned char *uncachedDestination = (unsigned char *)((unsigned int)cachedDestination | 0x20000000);
        for (index = 0; index < uncached->countA; index++) {
            cachedDestination[index] = uncachedDestination[index] = uncached->dataA[index];
        }
    }
    if (uncached->countB > 0) {
        unsigned char *cachedDestination = uncached->destinationB;
        unsigned char *uncachedDestination = (unsigned char *)((unsigned int)cachedDestination | 0x20000000);
        for (index = 0; index < uncached->countB; index++) {
            cachedDestination[index] = uncachedDestination[index] = uncached->dataB[index];
        }
    }
    _sceCd_cd_callback((int *)&g_cdFuncCurrent);
}
