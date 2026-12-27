#include "sly2.h"
#include "sw.h"
#include "button_po_api.h"
extern "C" {
extern int B_003E1C38;
int IrowFromLevelDesc(LEVELID *plevel)
{
    for (int irow = 0; irow < B_003E1C38; irow++) {
        if (FSameLevel(plevel, PdescFromLevelRow(irow)))
            return irow;
    }
    return -1;
}
}
