#include "sly2.h"
#include "gadgetobj.h"
extern "C" int FGadgetObjKept(GADGETOBJ *pgadget)
{
    int gadget = pgadget->gadget;
    if (gadget != 0x7 && gadget != 0xB)
        return 0;
    return 1;
}
