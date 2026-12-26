#include "sly2.h"
#include "sw.h"
extern LEVELID * B_003E1C40;
LEVELID * PdescFromLevelRow(int row)
{
    if (row == -1) return 0;
    return B_003E1C40 + row;
}
