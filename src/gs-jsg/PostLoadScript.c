/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "script.h"

struct LO;
void PostLoLoad(struct LO *plo);
void ResolveScriptObjects(struct SCRIPT *script);

void PostLoadScript(struct SCRIPT *script) {
    PostLoLoad((struct LO *)script);
    ResolveScriptObjects(script);
}
