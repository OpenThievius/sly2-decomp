#include "shd.h"
/* how many palettes each of the shader's frames has */
extern "C" int func_001EA688(const SHD *pshd)
{
    switch (pshd->kind) {
    case 1: return 2;
    case 7: return (pshd->grf & 0x20) ? 2 : 3;
    }
    return 1;
}
