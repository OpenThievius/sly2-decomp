extern "C" {
int PollSema(int);
int SignalSema(int);
int WaitSema(int);
extern int g_abMcReply;
extern int g_mcFunctionCurrent;
extern int g_idSemaMc;
extern int g_idSemaMcCallback;
int sceMcSync(int mode, int *command, int *result) {
    if (g_mcFunctionCurrent == 0) {
        return -1;
    }
    int failed;
    if (PollSema(g_idSemaMcCallback) < 0) failed = 1; else failed = 0;
    if (mode == 0 && failed != 0) {
        failed = 0;
        WaitSema(g_idSemaMcCallback);
    }
    int done = failed == 0;
    if (command != 0) {
        *command = g_mcFunctionCurrent;
    }
    if (done != 0) {
        g_mcFunctionCurrent = 0;
        if (result != 0) {
            *result = g_abMcReply;
        }
        SignalSema(g_idSemaMc);
    }
    return done;
}
}
