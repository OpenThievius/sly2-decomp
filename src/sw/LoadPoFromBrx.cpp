// SPDX-License-Identifier: GPL-3.0-or-later
#include "asmlabel.h"
#include "bislayout.h"
#include "so.h"
struct SO;
extern "C" void CSo_LoadFromBrx(SO *pso, BufferedStream *pbis);
extern "C" void LoadPoFromBrx(SO *self, BufferedStream *stream)
{
    CSo_LoadFromBrx(self, stream);
    stream->SkipBlock();
}
