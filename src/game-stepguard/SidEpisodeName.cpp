#include "types.h"
#include "textid.h"

extern "C" s32 SidEpisodeName(u32 episode) {
    s32 sid = -1;
    switch (episode) {
    case 0:
        sid = 0x6D + TEXT_ID_SHIFT;
        break;
    case 1:
        sid = 0x6E + TEXT_ID_SHIFT;
        break;
    case 2:
        sid = 0x6F + TEXT_ID_SHIFT;
        break;
    case 3:
        sid = 0x70 + TEXT_ID_SHIFT;
        break;
    case 4:
        sid = 0x71 + TEXT_ID_SHIFT;
        break;
    case 5:
        sid = 0x72 + TEXT_ID_SHIFT;
        break;
    case 6:
        sid = 0x73 + TEXT_ID_SHIFT;
        break;
    case 7:
        sid = 0x74 + TEXT_ID_SHIFT;
        break;
    case 8:
        sid = 0x75 + TEXT_ID_SHIFT;
        break;
    }
    return sid;
}
