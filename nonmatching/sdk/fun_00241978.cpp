#include "types.h"
extern volatile int D_002C67A0;  // volatile-ok: CD state shared with the interrupt
struct CdReply {
    int countA;
    int countB;
    unsigned char *destinationA;
    unsigned char *destinationB;
    unsigned char dataA[0x40];
    unsigned char dataB[0x40];
};
extern void func_002418D0(int *);
void func_00241978(CdReply *reply)
{
    CdReply *uncached = (CdReply *)((unsigned)reply | 0x20000000);
    for (int index = 0; index < uncached->countA; index++) {
        uncached->destinationA[index] = uncached->dataA[index];
        ((unsigned char *)((unsigned)uncached->destinationA | 0x20000000))[index] = uncached->dataA[index];
    }
    for (int index = 0; index < uncached->countB; index++) {
        uncached->destinationB[index] = uncached->dataB[index];
        ((unsigned char *)((unsigned)uncached->destinationB | 0x20000000))[index] = uncached->dataB[index];
    }
    func_002418D0((int *)&D_002C67A0);
}
