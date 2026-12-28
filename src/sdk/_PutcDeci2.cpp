extern "C" {
void deci2Putchar(int);
int _PutcDeci2(int, int, int argument) {
    if (argument != 0) {
        deci2Putchar(argument);
    }
    return 1;
}
}
