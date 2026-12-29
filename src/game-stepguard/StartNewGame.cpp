// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "sw.h"
#include "gamesave.h"
#include "titlemenu.h"

struct JT;
extern "C" {
void bevy_player_p18_gadget_refill(JT *, int);
void StartGameFromSave(SAVEDATA *);
extern SW g_sw;
extern JT *g_2e1e40;
extern JT *g_2dd5bc;
extern JT *g_2f7900;
}

/* Starts a new game: clears the saved play time, refills the gadgets of the three players and starts from the save data. */
extern "C" void StartNewGame(void *pmenu)
{
#ifdef VERSION_EU
    ((TITLEMENU *)pmenu)->fNewGamePending = 0;
#endif
    g_savedata.SetFloat(g_sw.psavepathDt, 0.0f);
    if (g_2e1e40)
        bevy_player_p18_gadget_refill(g_2e1e40, 1);
    if (g_2dd5bc)
        bevy_player_p18_gadget_refill(g_2dd5bc, 1);
    if (g_2f7900)
        bevy_player_p18_gadget_refill(g_2f7900, 1);
    StartGameFromSave(&g_savedata);
}

#ifdef VERSION_EU
#include "pausemenu.h"
extern "C" {
struct LO;
LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
void GetLanguageSet(int *, int **);
void *memset(void *, int, unsigned);
void PauseMenu_Push(PAUSEMENU *, int, PAUSEITEM *, BLOT *, PAUSELABELS *);
void SelectLanguage(PAUSEITEM *);
extern int g_language;
extern PAUSEMENU g_pausemenu;
extern PAUSEITEM g_apauseitemLanguage[];
extern int g_apausekindLanguage[];
extern PAUSELABELS D_002C35F0;
int GetDemoLanguage();                 /* the demo's own number for the language in use */
void ShutdownForDemo();                /* stops the other threads, the DMA, the GS and the sound */
void sceSifInitRpc(int);
void sceSifExitCmd();                  /* removes the SIF command handler of DMA channel 5 */
int sprintf(char *, const char *, ...);
int printf(const char *, ...);
void LoadExecPS2(const char *, int, char **);
extern char g_achzDemoLanguage[];      /* the demo's first argument */
extern const char *g_pchzDemo;
extern char *g_apchzDemoArguments[11];
}

/* Opens the language page with the language in use first. */
void TitleMenu_OpenLanguageMenu(TITLEMENU *menu)
{
    void *blot = PloFindSwObject_thunk(&g_sw, 5, 0x5D6, 0);
    if (blot != 0) {
        int clanguage;
        int *ailanguage;
        GetLanguageSet(&clanguage, &ailanguage);
        int ilanguageCur = 0;
        for (int ilanguage = 0; ilanguage < clanguage; ilanguage++) {
            if (ailanguage[ilanguage] == g_language) {
                ilanguageCur = ilanguage;
                break;
            }
        }
        for (int iitem = 0; iitem < clanguage; iitem++) {
            int language = ailanguage[(iitem + ilanguageCur) % clanguage];
            PAUSEITEM *item = &g_apauseitemLanguage[iitem];
            memset(item, 0, sizeof(PAUSEITEM));
            int kind = g_apausekindLanguage[language];
            item->citemSub = language;
            item->pfnActivate = SelectLanguage;
            item->kind = kind;
        }
        PauseMenu_Push(&g_pausemenu, clanguage, g_apauseitemLanguage, (BLOT *)blot, &D_002C35F0);
    }
}

/* Shuts the game down and starts the demo on the disc, with the language as its first argument. */
void TitleMenu_LaunchDemo(TITLEMENU *menu)
{
    sprintf(g_achzDemoLanguage, "%d", GetDemoLanguage());
    ShutdownForDemo();
    sceSifInitRpc(0);
    sceSifExitCmd();
    printf("Launching %s...\n", g_pchzDemo);
    LoadExecPS2(g_pchzDemo, 11, g_apchzDemoArguments);
    for (;;)
        ;
}
#endif
