#include "vifs.h"
extern "C" {
void EnsureVu1Code__FP4VIFSPvT1(void *vifs, char *start, char *end);
void AddDmaCnt__4DMAS(DMAS *dmas);
sptr WriteVifFlush(VIFS *vifs);
void AddDmaCallTag(DMAS *dmas, QW *chain);
void AddVifBaseOffset__4VIFSii(void *, int, int);
void AddVifUnpack__4VIFS3UPKiPvi(void *, int, int, void *, int);
void AddVifMscal__4VIFSPv(void *, void *);
sptr WriteVifFlushA(VIFS *vifs);
void AddVifDirect__4VIFSiP2QWi(VIFS *vifs, s32 quadwordCount, QW *data, s32 interrupt);
void EndDmaCnt__4DMAS(DMAS *dmas);
extern char RO_0025AFA0[], RO_0025B870[], g_aqwDrawEnvVif[], B_004421A0[], B_004424B0[], B_004424D0[], B_004424F0[], B_00442520[], B_004425A0[], B_00442560[], B_00442240[], VU1_ENTRY_C0[], VU1_ENTRY_100[];
}
extern "C" void func_00211A80(void *vifs)
{
    EnsureVu1Code__FP4VIFSPvT1(vifs, RO_0025AFA0, RO_0025B870);
    AddDmaCnt__4DMAS((DMAS *)vifs);
    WriteVifFlush((VIFS *)vifs);
    AddDmaCallTag((DMAS *)vifs, (QW *)g_aqwDrawEnvVif);
    AddVifBaseOffset__4VIFSii(vifs, 0, 0);
    AddVifUnpack__4VIFS3UPKiPvi(vifs, UPK_V4_32, 7, B_004421A0, 0xD);
    AddVifUnpack__4VIFS3UPKiPvi(vifs, UPK_V4_32, 2, B_004424B0, 0x15);
    AddVifUnpack__4VIFS3UPKiPvi(vifs, UPK_V4_32, 2, B_004424D0, 0x17);
    AddVifUnpack__4VIFS3UPKiPvi(vifs, UPK_V4_32, 3, B_004424F0, 0x19);
    AddVifUnpack__4VIFS3UPKiPvi(vifs, UPK_V4_32, 4, B_00442520, 0x1C);
    AddVifUnpack__4VIFS3UPKiPvi(vifs, UPK_V4_32, 3, B_004425A0, 0x20);
    AddVifUnpack__4VIFS3UPKiPvi(vifs, UPK_V4_32, 4, B_00442560, 0x23);
    AddVifBaseOffset__4VIFSii(vifs, 0x32, 0x1E7);
    AddVifMscal__4VIFSPv(vifs, VU1_ENTRY_C0);
    WriteVifFlushA((VIFS *)vifs);
    AddVifDirect__4VIFSiP2QWi((VIFS *)vifs, 0x27, (QW *)B_00442240, 0);
    WriteVifFlushA((VIFS *)vifs);
    AddVifMscal__4VIFSPv(vifs, VU1_ENTRY_100);
    WriteVifFlushA((VIFS *)vifs);
    EndDmaCnt__4DMAS((DMAS *)vifs);
}
