#include "types.h"
struct SUBTITLE;

void func_002277D0(struct SUBTITLE *psubtitle, char *pchDestination);
extern s32 g_subtitle;

void func_00211390(char *pchDestination) {
    func_002277D0(&g_subtitle, pchDestination);
}
