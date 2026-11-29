#include "types.h"
#include "ee.h"
typedef struct Mpeg {
    u8 unknown_0x0[0x5A0];
    unsigned int field5A0;
    unsigned int field5A4;
    u8 unknown_0x5A8[0x6E0 - 0x5A8];
    unsigned int field6E0;
    unsigned int field6E4;
    u8 unknown_0x6E8[0x820 - 0x6E8];
    int field820;
    u8 unknown_0x824[0x830 - 0x824];
    unsigned int field830;
    u8 unknown_0x834[0x87C - 0x834];
    int bufferType;
    char buffer880[0x300];
    char bufferB80[0x300];
    char bufferE80[1];
} Mpeg;

extern char RO_STR_002AC290[];
void func_0024FA38(Mpeg *mpeg, char *message);

void func_0024A908(Mpeg *mpeg)
{
    EE_REGISTER(volatile unsigned int, 0x10002010) = (EE_REGISTER(volatile unsigned int, 0x10002010) & 0xFF7FFFFF) | 0x800000;
    if (mpeg->bufferType == 0) {
        unsigned int scratchpad = 0x70000000;
        mpeg->field830 = scratchpad + 0x3600;
        mpeg->field5A0 = scratchpad;
        mpeg->field5A4 = scratchpad + 0x1800;
        mpeg->field6E0 = scratchpad + 0x1B00;
        mpeg->field6E4 = scratchpad + 0x3300;
        mpeg->field820 = 0;
    } else if (mpeg->bufferType == 1) {
        mpeg->field830 = (uptr)mpeg->bufferE80;
        mpeg->field5A4 = ((uptr)mpeg->buffer880 & 0xFFFFFFF) | 0x30000000;
        mpeg->field6E4 = ((uptr)mpeg->bufferB80 & 0xFFFFFFF) | 0x30000000;
        mpeg->field5A0 = 0;
        mpeg->field6E0 = 0;
        mpeg->field820 = 0;
    } else {
        func_0024FA38(mpeg, "Unknown buff type.");
    }
}
