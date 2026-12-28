extern "C" {
struct DMAS;
void AddDmaCnt__4DMAS(DMAS *dmas);
void AddVifMscal__4VIFSPv(void *, void *);
void WriteVifFlushA(void *);
void EndDmaCnt__4DMAS(DMAS *dmas);
extern char VU1_ENTRY_C0[];
void func_00211C10(DMAS *vifs) {
    AddDmaCnt__4DMAS(vifs);
    AddVifMscal__4VIFSPv(vifs, VU1_ENTRY_C0);
    WriteVifFlushA(vifs);
    EndDmaCnt__4DMAS(vifs);
}
}
