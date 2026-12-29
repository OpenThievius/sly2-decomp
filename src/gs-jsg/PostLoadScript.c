/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "script.h"

struct SCRIPT;
struct LO;
struct LO;
void PostLoLoad(struct LO *plo);
void ResolveScriptObjects(struct SCRIPT *pscript);

void PostLoadScript(struct SCRIPT *script) {
    PostLoLoad((struct LO *)script);
    ResolveScriptObjects(script);
}
