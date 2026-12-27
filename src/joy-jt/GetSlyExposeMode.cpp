#include "sly.h"
extern "C" {
int func_001409B8();
int GetSlyExposeMode(SLY *self) {
    int mode = func_001409B8();
    if (mode == -1) {
        switch (self->jts) {
        case 1:
        case 5:
        case 6:
        case 9:
            return 1;
        default:
            return -1;
        }
    }
    return mode;
}
}
