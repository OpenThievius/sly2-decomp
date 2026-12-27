// SPDX-License-Identifier: GPL-3.0-or-later
#include "asmlabel.h"
#include "bislayout.h"
extern "C" void CSo_LoadFromBrx(void *, BufferedStream *);
extern "C" void LoadPoFromBrx(void *self, BufferedStream *stream)
{
    CSo_LoadFromBrx(self, stream);
    stream->SkipBlock();
}
