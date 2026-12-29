#include "sly2.h"
#include "sw.h"
#include "button_po_api.h"
extern "C" {
extern int g_clevel;
int IrowFromLevelDesc(LEVELID *plevel)
{
    for (int irow = 0; irow < g_clevel; irow++) {
        if (FSameLevel(plevel, PdescFromLevelRow(irow)))
            return irow;
    }
    return -1;
}
}
