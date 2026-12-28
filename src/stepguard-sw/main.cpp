#include "new_14d1d0_api.h"
#include "clock.h"
#include "cm.h"
#include "joy.h"
#include "sw.h"
#include "wipe.h"

extern "C" {
void StartupAll(void);
void func_001613A8(void);
void ExecuteSwLoadRequest(SW *);
void UpdateSw(SW *);
void func_001CDA80(SW *);
void FlushRenderRecords(SW *);
int FUpdateSwDuringWipe(WIPE *);
void UpdateWipe(WIPE *);
}
struct CGc { void UpdateRecyclable(); };
void UpdateJoy(JOY *);
void UpdateCd(void);
extern "C" void CGc_Update(DL *dl);
void OpenFrame(void);
void CloseFrame(void);
extern "C" {
extern int B_002E2050, B_002E2054, g_2be538;
extern WIPE *g_2dd644;
extern JOY g_joy;
extern SW g_sw;
struct DL;
extern DL g_gc;
}
#ifdef VERSION_EU
#include "titlemenu.h"
extern "C" void DrainRenderFrames(int);
#endif
#ifdef __mips__
int main(int argc, int argv) {
    B_002E2050 = argc;
    B_002E2054 = argv;
#else
int main(int argc, char **argv) { /* host: the argument array is a pointer array */
    B_002E2050 = argc;
    B_002E2054 = (int)(__INTPTR_TYPE__)argv;
#endif
    StartupAll();
    func_001613A8();
    for (;;) {
        ExecuteSwLoadRequest(&g_sw);
        UpdateJoy(&g_joy);
        UpdateCd();
        func_0014D470(&g_cm);
        MarkClockTick__FP5CLOCK(&g_2dded0, 0);
        UpdateSw(&g_sw);
        CGc_Update(&g_gc);
        OpenFrame();
        if (g_2dd644 == 0 || FUpdateSwDuringWipe(g_2dd644)) {
            func_001CDA80(&g_sw);
            FlushRenderRecords(&g_sw);
            ((CGc *)&g_gc)->UpdateRecyclable();
        }
        if (g_2dd644) UpdateWipe(g_2dd644);
        CloseFrame();
        g_2be538++;
#ifdef VERSION_EU
        if (g_titlemenu.fLaunchDemo) {
            DrainRenderFrames(0);
            TitleMenu_LaunchDemo(&g_titlemenu);
        }
#endif
    }
}
