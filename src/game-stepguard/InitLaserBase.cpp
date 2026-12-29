#include "so.h"
extern "C" void InitSo(SO *);
extern "C" void InitLaserBase(SO *so)
{
    InitSo(so);
    so->grfso |= 0x400000000UL;
}
