extern "C" {
int DemuxPssStream(int, int, int, int, int);
int sceMpegDemuxPss(int first, int second, int third) {
    return DemuxPssStream(first, second, third, 0, -1);
}
}
