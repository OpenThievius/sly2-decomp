extern "C" {
extern void (*g_pfnGetEhContext)(void);
void eh_context_static(void);
}
extern "C" void eh_context_initialize(void) {
    void (*handler)(void) = eh_context_static;
    g_pfnGetEhContext = handler;
    handler();
}
