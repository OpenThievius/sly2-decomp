extern "C" {
int Deci2Call(int, int *);
void kputs(int arg0) {
    int buf[4];
    buf[0] = arg0;
    Deci2Call(0x10, buf);
}
}
