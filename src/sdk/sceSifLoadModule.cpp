extern "C" {
int _sceSifLoadModuleBuffer(int, int, int, int *);
int sceSifLoadModule(int first, int second, int third) {
    int result[4];
    return _sceSifLoadModuleBuffer(first, second, third, result);
}
}
