#include "types.h"
extern "C" {
struct Payload_238F38 { unsigned char bytes[0xFC]; };
struct Command_238F38 { int command; int size; u8 unknown_0x8[0xFC]; Payload_238F38 data; };
int _lf_bind(void);
int func_00238E70(void);
void *memcpy(void *, const void *, unsigned int);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern Command_238F38 g_abLoadFileBuffer;
extern char g_clientdataLoadFile[];
int _sceSifLoadModuleBuffer(int command, int size, void *data, int *output) {
    if (_lf_bind() < 0) {
        return -0x10000;
    }
    if (func_00238E70() != 0) {
        return -0x10004;
    }
    g_abLoadFileBuffer.command = command;
    if (data != 0) {
        if (size >= 0xFD) {
            g_abLoadFileBuffer.data = *(Payload_238F38 *)data;
            g_abLoadFileBuffer.size = 0xFC;
        } else {
            memcpy(&g_abLoadFileBuffer.data, data, size);
            g_abLoadFileBuffer.size = size;
        }
    } else {
        g_abLoadFileBuffer.size = 0;
    }
    if (sceSifCallRpc(g_clientdataLoadFile, 6, 0, &g_abLoadFileBuffer, 0x200, &g_abLoadFileBuffer, 8, 0, 0) < 0) {
        return -0x10001;
    }
    int status = g_abLoadFileBuffer.command;
    *output = g_abLoadFileBuffer.size;
    return status;
}
}
