extern char g_achDeci2Line[];
extern int g_cchDeci2Putchar;
void kputs(char *text);
void deci2Putchar(int character)
{
    int index = g_cchDeci2Putchar;
    if (index >= 0x7E) {
        g_cchDeci2Putchar = 0;
        g_achDeci2Line[0x7F] = 0;
        kputs(g_achDeci2Line);
        index = g_cchDeci2Putchar;
    }
    if (character == 0xA) {
        g_cchDeci2Putchar = 0;
        g_achDeci2Line[index] = character;
        g_achDeci2Line[index + 1] = 0;
        kputs(g_achDeci2Line);
        return;
    }
    g_cchDeci2Putchar = index + 1;
    g_achDeci2Line[index] = character;
}
