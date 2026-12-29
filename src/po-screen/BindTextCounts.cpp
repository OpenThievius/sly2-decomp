#include "sw.h"
extern "C" int sprintf(char *, const char *, ...);
extern SW g_sw;
extern "C" void BindTextCounts(char *text)
{
    sprintf(text, "%d/%d", g_sw.cclueFound, g_sw.cclueMax);
}
