#include "sly2.h"
#include "cfont.h"
extern CFONT *B_002DE760;
extern CFONT *B_002DE9F0;
extern "C" void InitFonts();
extern "C" void StartupFont()
{
    InitFonts();
    B_002DE760 = B_002DE9F0;
}
