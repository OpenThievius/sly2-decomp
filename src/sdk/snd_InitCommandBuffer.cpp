extern "C" {
void func_00234F48(char *, char *);
extern char *g_pSndReturns;
extern int D_002C4644;
void snd_InitCommandBuffer(char *arg0, int arg1) {
    D_002C4644 = arg1;
    g_pSndReturns = arg0;
    ((int *)arg0)[arg1 + 1] = 0;
    *(int *)arg0 = 0;
    func_00234F48(arg0, arg0 + 3);
    arg0 += arg1 * 4 + 4;
    func_00234F48(arg0, arg0 + 3);
}
}
