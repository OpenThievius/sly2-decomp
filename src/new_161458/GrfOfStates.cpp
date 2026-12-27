#include "new_161458_api.h"

extern "C" {

int GrfOfStates(int count, int *states) {
    int flags = 0;
    for (int index = 0; index < count; index++) {
        flags |= GrfOfState(states[index]);
    }
    return flags;
}
}
