#include "types.h"
#include "ee.h"
#include "mpeg.h"

extern char RO_STR_002AC290[];
void func_0024FA38(MPEGDEC *mpeg, const char *message);

void func_0024A908(MPEGDEC *mpeg)
{
    EE_REGISTER(volatile unsigned int, 0x10002010) = (EE_REGISTER(volatile unsigned int, 0x10002010) & 0xFF7FFFFF) | 0x800000;
    if (mpeg->sameFrame == 0) {
        unsigned int scratchpad = 0x70000000;
        mpeg->output = (void *)(scratchpad + 0x3600);
        mpeg->buffers[0].base = (u8 *)scratchpad;
        mpeg->buffers[0].coefficients = (void *)(scratchpad + 0x1800);
        mpeg->buffers[1].base = (u8 *)(scratchpad + 0x1B00);
        mpeg->buffers[1].coefficients = (void *)(scratchpad + 0x3300);
        mpeg->bufferIndex = 0;
    } else if (mpeg->sameFrame == 1) {
        mpeg->output = (u8 *)(mpeg + 1) + 0x600;
        mpeg->buffers[0].coefficients = (void *)(EE_PHYSICAL((uptr)(mpeg + 1)) | 0x30000000);
        mpeg->buffers[1].coefficients = (void *)(EE_PHYSICAL((uptr)(mpeg + 1) + 0x300) | 0x30000000);
        mpeg->buffers[0].base = 0;
        mpeg->buffers[1].base = 0;
        mpeg->bufferIndex = 0;
    } else {
        func_0024FA38(mpeg, "Unknown buff type.");
    }
}
