extern "C" {
extern char g_sw[];
extern int D_002C3D10[];
int CploFindSwObjectsByClass(void *, int, int, int, int, int);
void AddGuardIgnoredClass(void *, int);
}
extern "C" void func_00206DB0(void *pguard)
{
    for (unsigned i = 0; i < 5; i++) {
        int cid = D_002C3D10[i];
        if (CploFindSwObjectsByClass(g_sw, 0x605, cid, 0, 0, 0) != 0)
            AddGuardIgnoredClass(pguard, cid);
    }
}
