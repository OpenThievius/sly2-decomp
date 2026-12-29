extern "C" {
extern void (*g_pfnTerminate)(void);
void __terminate(void) {
    (*g_pfnTerminate)();
}
}
