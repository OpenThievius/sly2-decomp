#include "sohit.h"
struct SO;
extern "C" void PostSoLoad(SO *pso);
extern "C" void func_0017F138(SOHIT *psohit)
{
    PostSoLoad(psohit);
    psohit->Slot83();
}
