#include "vifs.h"
extern "C" {
void EnsureVu1Code__FP4VIFSPvT1(void *vifs, char *start, char *end);
void AddDmaCnt__4DMAS(void *);
void WriteVifFlush(void *);
void AddDmaCallTag(void *, void *);
void AddVifBaseOffset__4VIFSii(void *, int, int);
void AddVifUnpack__4VIFS3UPKiPvi(void *, int, int, void *, int);
void AddVifMscal__4VIFSPv(void *, void *);
void WriteVifFlushA(void *);
void AddVifDirect__4VIFSiP2QWi(void *, int, void *, int);
void EndDmaCnt__4DMAS(void *);
extern char RO_0025AFA0[], RO_0025B870[], B_002DF800[], B_004421A0[], B_004424B0[], B_004424D0[], B_004424F0[], B_00442520[], B_004425A0[], B_00442560[], B_00442240[], VU1_ENTRY_C0[], VU1_ENTRY_100[];
}
void func_00211A80(void *vifs)
{
    EnsureVu1Code__FP4VIFSPvT1(vifs, RO_0025AFA0, RO_0025B870);
    AddDmaCnt__4DMAS(vifs);
    WriteVifFlush(vifs);
    AddDmaCallTag(vifs, B_002DF800);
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
    WriteVifFlushA(vifs);
    AddVifDirect__4VIFSiP2QWi(vifs, 0x27, B_00442240, 0);
    WriteVifFlushA(vifs);
    AddVifMscal__4VIFSPv(vifs, VU1_ENTRY_100);
    WriteVifFlushA(vifs);
    EndDmaCnt__4DMAS(vifs);
}
