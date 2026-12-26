#include "m2c_macros.h"
#include "textid.h"

s32 SidEpisodeName(u32 arg0) {
    s32 var_a1;

    var_a1 = -1;
    switch (arg0) {
    case 0:
        var_a1 = 0x6D + TEXT_ID_SHIFT;
        break;
    case 1:
        var_a1 = 0x6E + TEXT_ID_SHIFT;
        break;
    case 2:
        var_a1 = 0x6F + TEXT_ID_SHIFT;
        break;
    case 3:
        var_a1 = 0x70 + TEXT_ID_SHIFT;
        break;
    case 4:
        var_a1 = 0x71 + TEXT_ID_SHIFT;
        break;
    case 5:
        var_a1 = 0x72 + TEXT_ID_SHIFT;
        break;
    case 6:
        var_a1 = 0x73 + TEXT_ID_SHIFT;
        break;
    case 7:
        var_a1 = 0x74 + TEXT_ID_SHIFT;
        break;
    case 8:
        var_a1 = 0x75 + TEXT_ID_SHIFT;
        break;
    }
    return var_a1;
}
