#include "sw.h"
#include "clock.h"
extern SW B_003DD490;
extern "C" int sprintf(char *, const char *, ...);
static inline float Clamp(float value, float low) { return value < low ? low : value; }
extern "C" void func_00210F80(char *text)
{
    float start = g_2dded0.t;
    float elapsed = ((float)B_003DD490.tEmit) - start;
    int total = (int)Clamp(elapsed, 0.0f);
    int minutes = total / 60;
    sprintf(text, "%d:%02d", minutes, total - minutes * 60);
}
