#include "sly2.h"
#include "sw.h"
extern LEVELID * B_003E1C40;
extern "C" LEVELID * PdescFromLevelRow(int irow)
{
    if (irow == -1) return 0;
    return B_003E1C40 + irow;
}
