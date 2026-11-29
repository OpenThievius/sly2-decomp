#include "types.h"
#include "memcard.h"
extern "C" {
int McSync(void *, int, int, int *);
int sceMcWrite(int, void *, int);

/* Returns McSync's result: retail leaves it in $v0 for the caller (load_file_from_disc reads it). */
int McWrite(SAVE *psave, int fd, void *pvBuffer, int cb, int *pcbDone) {
    return McSync(&psave->mc, sceMcWrite(fd, pvBuffer, cb), 6, pcbDone);
}

}
