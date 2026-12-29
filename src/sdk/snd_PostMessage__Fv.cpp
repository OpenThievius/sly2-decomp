extern "C" {
int snd_FlushSoundCommands(void);
extern int *g_apSndCommandBuffer[];
extern int g_iSndBatch;
void snd_PostMessage__Fv(void) {
    int *counter = g_apSndCommandBuffer[g_iSndBatch];
    *counter += 1;
    snd_FlushSoundCommands();
}
}
