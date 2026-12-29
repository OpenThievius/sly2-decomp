extern "C" {
extern unsigned char g_achGlyphSpecial[];
extern int g_apfont[];
int PfontFromCh(int ch) {
    int code = ch & 0xFF;
    int index;
    for (index = 0; index < 2 && code != g_achGlyphSpecial[index]; index++) {
    }
    if (index < 2) return g_apfont[index];
    return 0;
}
}
