extern "C" {
#include "types.h"
#include "memcard.h"

s32 sceMcRead(s32, void *, s32);
s32 McSync(void *, s32, s32, s32 *);

s32 McRead(SAVE *psave, s32 fd, void *pvBuffer, s32 cb, s32 *pcbDone) {
    return McSync(&psave->mc, sceMcRead(fd, pvBuffer, cb), 5, pcbDone);
}

}
