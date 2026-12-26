// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "sw.h"
#include "gamesave.h"
#include "titlemenu.h"

struct JT;
extern "C" {
void bevy_player_p18_gadget_refill(JT *, int);
void StartGameFromSave(SAVEDATA *);
extern SW B_003DD490;
extern JT *g_2e1e40;
extern JT *g_2dd5bc;
extern JT *g_2f7900;
}

/* Starts a new game: clears the saved play time, refills the gadgets of the three players and starts from the save data. */
void StartNewGame(void *pmenu)
{
#ifdef VERSION_EU
    ((TITLEMENU *)pmenu)->fNewGamePending = 0;
#endif
    B_003D4A60.SetFloat(B_003DD490.psavepathDt, 0.0f);
    if (g_2e1e40)
        bevy_player_p18_gadget_refill(g_2e1e40, 1);
    if (g_2dd5bc)
        bevy_player_p18_gadget_refill(g_2dd5bc, 1);
    if (g_2f7900)
        bevy_player_p18_gadget_refill(g_2f7900, 1);
    StartGameFromSave(&B_003D4A60);
}

#ifdef VERSION_EU
extern "C" {
int GetDemoLanguage();                 /* 0x1A2D28: the demo's own number for the language in use */
void ShutdownForDemo();                /* 0x1A7AD0: stops the other threads, the DMA, the GS and the sound */
void sceSifInitRpc(int);
void sceSifExitCmd();                  /* 0x237578: removes the SIF command handler of DMA channel 5 */
int sprintf(char *, const char *, ...);
int printf(const char *, ...);
void LoadExecPS2(const char *, int, char **);
extern char g_achzDemoLanguage[];      /* 0x2CA9C8: the demo's first argument */
extern const char *g_pchzDemo;         /* 0x2CA9C0 */
extern char *g_apchzDemoArguments[11]; /* 0x2CA9D8 */
}

/* Shuts the game down and starts the demo on the disc, with the language as its first argument (0x1DE148). */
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
