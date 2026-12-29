extern "C" unsigned GetIpuBits(char *mpeg, unsigned count);
extern "C" void _copyrightExtension(char *arg0) {
    GetIpuBits(arg0, 1);
    GetIpuBits(arg0, 8);
    GetIpuBits(arg0, 1);
    GetIpuBits(arg0, 7);
    GetIpuBits(arg0, 1);
    GetIpuBits(arg0, 0x14);
    GetIpuBits(arg0, 1);
    GetIpuBits(arg0, 0x16);
    GetIpuBits(arg0, 1);
    GetIpuBits(arg0, 0x16);
}
