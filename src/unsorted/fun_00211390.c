#include "types.h"
struct SUBTITLE;

void CopySubtitleText(struct SUBTITLE *psubtitle, char *pchDestination);
extern s32 g_subtitle;

void func_00211390(char *pchDestination) {
    CopySubtitleText(&g_subtitle, pchDestination);
}
