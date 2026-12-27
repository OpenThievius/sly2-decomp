extern "C" {
int GrfsgsFromSgs(int);

int GrfsgsFromAsgs(int csgs, int *asgs) {
    int grfsgs = 0;
    for (int isgs = 0; isgs < csgs; isgs++)
        grfsgs |= GrfsgsFromSgs(asgs[isgs]);
    return grfsgs;
}
}
