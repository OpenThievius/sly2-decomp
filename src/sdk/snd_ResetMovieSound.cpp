extern "C" {
int snd_SendIOPCommandAndWait(int, int, int);
void snd_ResetMovieSound(void) {
    snd_SendIOPCommandAndWait(0x3D, 0, 0);
}
}
