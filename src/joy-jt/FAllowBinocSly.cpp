#include "sly.h"
extern "C" int FAllowBinocSly(SLY *pjt)
{
    switch (pjt->jts) {
    case 0:
    case 1:
    case 5:
    case 10:
    case 12:
    case 24:
        return 1;
    }
    return 0;
}
