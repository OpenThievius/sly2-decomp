#include "sly2.h"
#include "sw.h"
extern LEVELID * g_alevelid;
extern "C" LEVELID * PdescFromLevelRow(int irow)
{
    if (irow == -1) return 0;
    return g_alevelid + irow;
}
