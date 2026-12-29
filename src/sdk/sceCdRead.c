/* SPDX-License-Identifier: GPL-3.0-or-later */
struct CdReadCommand {
    int lsn;
    int sectors;
    void *buffer;
    unsigned char mode[4];
    void *result;
    void *status;
};

extern volatile int D_002C6778; // volatile-ok: CD library state flag (bit 0: skip the ready check, bit 1: skip the cache write-back), a library state flag shared between threads
extern int D_002C6750;
extern volatile int g_cdFuncCurrent; // volatile-ok: CD busy flag, written by the interrupt callback _sceCd_cd_callback
extern volatile int g_fCdCommandPending; // volatile-ok: command pending flag, cleared by the interrupt callback _sceCd_cd_callback
extern volatile int D_002C6768; // volatile-ok: CD library semaphore id, shared between threads and signalled by the interrupt callback _sceCd_cd_callback
extern struct CdReadCommand g_cdreadrequest;
extern char g_abCdReadReply[];
extern int g_cdReadPos;
extern char g_clientdataCdNcmd[];

int sceCdNcmdDiskReady(void);
int PrepareCdNCommand(int);
void func_0023B170(void *, int);
void func_00236960(const char *, ...);
int sceSifCallRpc(void *, int, int, void *, int, void *, void *, void *, void *);
void SignalSema(int);
void CopyCdReadReply(void);

int sceCdRead(int lsn, int sectors, void *buffer, unsigned char *mode)
{
    struct CdReadCommand *command = &g_cdreadrequest;
    int size;

    if (!(D_002C6778 & 1) && sceCdNcmdDiskReady() == 6) {
        return 0;
    }
    if (PrepareCdNCommand(4) == 0) {
        return 0;
    }
    command->lsn = lsn;
    command->sectors = sectors;
    command->buffer = buffer;
    command->mode[0] = mode[0];
    command->mode[1] = mode[1];
    command->mode[2] = mode[2];
    command->result = g_abCdReadReply;
    command->status = &g_cdReadPos;
    switch (mode[2]) {
    case 1:
        size = sectors * 0x918;
        break;
    case 2:
        size = sectors * 0x924;
        break;
    case 0:
    default:
        size = sectors << 11;
        break;
    }
    g_cdReadPos = 0;
    if (!(D_002C6778 & 2)) {
        func_0023B170(buffer, size);
    }
    func_0023B170(g_abCdReadReply, 0x90);
    func_0023B170(command, 0x18);
    func_0023B170(&g_cdReadPos, 4);
    if (D_002C6750 > 0) {
        func_00236960("call cdread cmd\n");
    }
    g_cdFuncCurrent = 1;
    g_fCdCommandPending = 1;
    if (sceSifCallRpc(g_clientdataCdNcmd, 1, 1, command, 0x18, 0, 0, CopyCdReadReply, g_abCdReadReply) < 0) {
        g_cdFuncCurrent = 0;
        g_fCdCommandPending = 0;
        SignalSema(D_002C6768);
        return 0;
    }
    if (D_002C6750 > 0) {
        func_00236960("cdread end\n");
    }
    return 1;
}
