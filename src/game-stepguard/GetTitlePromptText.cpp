#include "cref.h"
#include "sw.h"
#include "joy.h"
#include "memcard.h"
extern JOY B_002DFC00;
extern SAVE B_002E65E0;
extern SW B_003DD490;
extern "C" const char RO_002A7A70[];
extern "C" char *strcpy(char *, const char *);
extern "C" char *strcat(char *, const char *);
extern "C" CRef RefGetGameSaveValue(SAVEPATH *, SAVEDATA *);
extern "C" int func_001A2C98();
const char *PchzStringFromId(void *, int);

extern "C" void GetTitlePromptText(char *pchz)
{
    if (B_002DFC00.joys == 1 && B_002DFC00.joyk == 0) {
        strcpy(pchz, PchzStringFromId(&B_003DD490, 9));
        return;
    }
    float tPlayed = 0.0f;
    if (B_002E65E0.pslotNewest != 0) {
        tPlayed = RefGetGameSaveValue(B_003DD490.psavepathDt, &B_002E65E0.pslotNewest->data).m_tag.m_g;
    }
    int sid = (tPlayed != 0.0f) ? 6 : 5;
    strcpy(pchz, PchzStringFromId(&B_003DD490, sid));
    strcat(pchz, RO_002A7A70);
    strcat(pchz, PchzStringFromId(&B_003DD490, 8));
    if (func_001A2C98() > 1) {
        strcat(pchz, RO_002A7A70);
        strcat(pchz, PchzStringFromId(&B_003DD490, 0x56));
    }
}
