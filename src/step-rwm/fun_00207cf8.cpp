extern "C" {
int GrfsgsFromRef(void *);
void *PguardanimEnsure(void *, int);
void func_00207C48(void *, void *, int, int, int, int);
void BindAnimref(void *, void *);
}
extern "C" void func_00207CF8(void *pguard, void *pref, int oid0, int oid1, int oid2, int oid3)
{
    void *panim = PguardanimEnsure(pguard, GrfsgsFromRef(pref));
    func_00207C48(pguard, pref, oid0, oid1, oid2, oid3);
    BindAnimref(panim, pguard);
}
