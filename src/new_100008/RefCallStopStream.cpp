// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct SND;
struct SNDSYSTEM;
extern "C" void StopStream(SNDSYSTEM *stream);

extern "C" CRef RefCallStopStream(SND *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    StopStream((SNDSYSTEM *)object);
    return ref;
}
