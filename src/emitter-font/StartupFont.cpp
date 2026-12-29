#include "sly2.h"
#include "cfont.h"
extern CFONT *g_pfontDefault;
extern CFONT *g_apfont;
extern "C" void InitFonts();
extern "C" void StartupFont()
{
    InitFonts();
    g_pfontDefault = g_apfont;
}
