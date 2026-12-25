#include "asmlabel.h"
struct BufferedStream { void SkipBlock() SLY2_ASM_LABEL("SkipBufferedBlock"); };
extern "C" void CSo_LoadFromBrx(void *, BufferedStream *);
extern "C" void LoadPoFromBrx(void *self, BufferedStream *stream)
{
    CSo_LoadFromBrx(self, stream);
    stream->SkipBlock();
}
