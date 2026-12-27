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
extern "C" void MarkClockTick__FP5CLOCK(CLOCK *, int);
extern "C" void CGc_Update(void *);
void OpenFrame(void);
void CloseFrame(void);
extern "C" {
extern int B_002E2050, B_002E2054, g_2be538;
extern WIPE *g_2dd644;
extern JOY B_002DFC00;
extern SW B_003DD490;
extern char B_003D9E70[];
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
        ExecuteSwLoadRequest(&B_003DD490);
        UpdateJoy(&B_002DFC00);
        UpdateCd();
        func_0014D470(&B_002DDF40);
        MarkClockTick__FP5CLOCK(&g_2dded0, 0);
        UpdateSw(&B_003DD490);
        CGc_Update(B_003D9E70);
        OpenFrame();
        if (g_2dd644 == 0 || FUpdateSwDuringWipe(g_2dd644)) {
            func_001CDA80(&B_003DD490);
            FlushRenderRecords(&B_003DD490);
            ((CGc *)B_003D9E70)->UpdateRecyclable();
        }
        if (g_2dd644) UpdateWipe(g_2dd644);
        CloseFrame();
        g_2be538++;
#ifdef VERSION_EU
        if (B_003DA530.fLaunchDemo) {
            DrainRenderFrames(0);
            TitleMenu_LaunchDemo(&B_003DA530);
        }
#endif
    }
}
