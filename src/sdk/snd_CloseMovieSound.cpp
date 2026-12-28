extern "C" {
int snd_SendIOPCommandAndWait(int, int, int);
void snd_CloseMovieSound(void) {
    snd_SendIOPCommandAndWait(0x3C, 0, 0);
}
}
