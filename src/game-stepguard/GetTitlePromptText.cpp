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

#ifdef VERSION_EU
#include "blot.h"
#include "clock.h"
#include "titlemenu.h"
extern "C" void func_001A2C48(int *, int **);
extern "C" int B_002E1E54;
extern "C" const char *g_apchzLanguagePrompt[15]; /* "- Language" in each language, null for one without */
float GModPositive(float value, float modulus);

#define LANGUAGE_PROMPT_SECONDS 1.75f /* each language's turn */
#define LANGUAGE_PROMPT_BLANK_SECONDS 0.25f /* the blank end of a turn */

/* The title's prompt: the start line once the language is settled, then the language button's name in each offered language in turn. */
extern "C" void GetTitlePromptText(char *pchz, int, BLOT *pblot)
{
    if (!FTitleMenuNeedsLanguage(&B_003DA530) && B_002DFC00.joys == 1 && B_002DFC00.joyk == 0) {
        strcpy(pchz, PchzStringFromId(&B_003DD490, 9));
        return;
    }
    if (!FTitleMenuNeedsLanguage(&B_003DA530)) {
        float tPlayed = 0.0f;
        if (B_002E65E0.pslotNewest != 0) {
            tPlayed = RefGetGameSaveValue(B_003DD490.psavepathDt, &B_002E65E0.pslotNewest->data).m_tag.m_g;
        }
        int sid = (tPlayed != 0.0f) ? 6 : 5;
        strcpy(pchz, PchzStringFromId(&B_003DD490, sid));
        strcat(pchz, RO_002A7A70);
        strcat(pchz, PchzStringFromId(&B_003DD490, 8));
    }
    int clanguage;
    int *ailanguage;
    func_001A2C48(&clanguage, &ailanguage);
    if (clanguage < 2)
        return;
    int alanguage[15];
    int cprompt = 0;
    int ilanguageCur = 0;
    for (int ilanguage = 0; ilanguage < clanguage; ilanguage++) {
        if (ailanguage[ilanguage] == B_002E1E54) {
            ilanguageCur = ilanguage;
            break;
        }
    }
    for (int iprompt = 0; iprompt < clanguage; iprompt++) {
        int language = ailanguage[(iprompt + ilanguageCur) % clanguage];
        if (g_apchzLanguagePrompt[language] != 0)
            alanguage[cprompt++] = language;
    }
    if (cprompt > 0) {
        float tCycle = GModPositive(g_2dded0.tReal - pblot->time, cprompt * LANGUAGE_PROMPT_SECONDS);
        if (GModPositive(tCycle, LANGUAGE_PROMPT_SECONDS) >= LANGUAGE_PROMPT_SECONDS - LANGUAGE_PROMPT_BLANK_SECONDS)
            return;
        int iprompt = (int)(tCycle * (1.0f / LANGUAGE_PROMPT_SECONDS)) % cprompt;
        if (iprompt >= 0 && iprompt < cprompt) {
            strcat(pchz, RO_002A7A70);
            strcat(pchz, g_apchzLanguagePrompt[alanguage[iprompt]]);
        }
    }
}
#else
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
#endif
