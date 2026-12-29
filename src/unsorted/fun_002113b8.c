#include "types.h"
struct SUBTITLE;

struct SUBTITLE;
void FormatSubtitleGrf(struct SUBTITLE *sub, char *dst);
extern s32 g_subtitle;

void func_002113B8(char *pchDestination) {
    FormatSubtitleGrf(&g_subtitle, pchDestination);
}
