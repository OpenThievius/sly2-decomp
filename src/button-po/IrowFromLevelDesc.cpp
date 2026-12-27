#include "sly2.h"
#include "sw.h"
extern "C" {
extern int B_003E1C38;
LEVELID *PdescFromLevelRow(int irow);
int IrowFromLevelDesc(LEVELID *plevel)
{
    for (int irow = 0; irow < B_003E1C38; irow++) {
        if (FSameLevel(plevel, PdescFromLevelRow(irow)))
            return irow;
    }
    return -1;
}
}
