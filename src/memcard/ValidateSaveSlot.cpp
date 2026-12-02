#include "sw.h"
extern SW B_003DD490;
extern "C" {
int ValidateSaveData(int *);
int ValidateSaveSlot(void *save, void *slot) {
    ValidateSaveData(((int *)&B_003DD490.savevars));
    return 0;
}
}
