#include "m2c_macros.h"
#include "textid.h"

s32 SidEpisodeName(u32 episode) {
    s32 textId;

    textId = -1;
    switch (episode) {
    case 0:
        textId = 0x6D + TEXT_ID_SHIFT;
        break;
    case 1:
        textId = 0x6E + TEXT_ID_SHIFT;
        break;
    case 2:
        textId = 0x6F + TEXT_ID_SHIFT;
        break;
    case 3:
        textId = 0x70 + TEXT_ID_SHIFT;
        break;
    case 4:
        textId = 0x71 + TEXT_ID_SHIFT;
        break;
    case 5:
        textId = 0x72 + TEXT_ID_SHIFT;
        break;
    case 6:
        textId = 0x73 + TEXT_ID_SHIFT;
        break;
    case 7:
        textId = 0x74 + TEXT_ID_SHIFT;
        break;
    case 8:
        textId = 0x75 + TEXT_ID_SHIFT;
        break;
    }
    return textId;
}
