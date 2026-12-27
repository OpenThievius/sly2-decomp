#include "gadgetobj.h"
extern "C" {
int FReleaseGadgetObj(GADGETOBJ *gadget) {
    int state = gadget->state;
    switch (state) {
    case 1:
    case 2:
        gadget->SetState(3);
        break;
    }
    return 1;
}
}
