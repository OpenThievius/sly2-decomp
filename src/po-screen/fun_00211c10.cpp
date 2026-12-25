extern "C" {
void AddDmaCnt__4DMAS(void *);
void AddVifMscal__4VIFSPv(void *, void *);
void WriteVifFlushA(void *);
void EndDmaCnt__4DMAS(void *);
extern char VU1_ENTRY_C0[];
void func_00211C10(void *vifs) {
    AddDmaCnt__4DMAS(vifs);
    AddVifMscal__4VIFSPv(vifs, VU1_ENTRY_C0);
    WriteVifFlushA(vifs);
    EndDmaCnt__4DMAS(vifs);
}
}
