// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "alloc.h"
#include "bis.h"
#include "lo.h"
#include "sw.h"
#include "cloneset.h"
#include "dcb.h"
struct RGBA {
    unsigned char r, g, b, a;
    RGBA(const RGBA &rgba) { *this = rgba; }
};
struct ZPR_13DA18 { char ab[0x630]; };
class CFileLocation {
public:
    int n0;
    int n4;
    int kind;
    char pad[0x110 - 0xC];
    CFileLocation() { kind = 2; Clear(); }
    void Clear();
};
class CBinaryFileStream { public: CBinaryFileStream(int, void *, int); ~CBinaryFileStream(); char ab[0x70]; };
class CStackFrame { public: CStackFrame(); ~CStackFrame(); };
struct LOGO_13DA18 { int n0; };
struct PLOARRAY_13DA18 { int n0; int n4; int c; LO **aplo; };
extern "C" {
void StartupCatalog__Fv();
void *PvAllocSwImpl__Fi(ALLOCREQ *);
void *PvAllocSwClearImpl__Fi(ALLOCREQ *);
void *PvAllocStackImpl__Fi(ALLOCREQ *);
void StartLoadingLogo(LOGO_13DA18 *);
void StopLoadingLogo(LOGO_13DA18 *);
void func_001C9090(LOGO_13DA18 *, char *);
void LoadSndFromBrx(void *, CBinaryInputStream *);
void LoadSndBank(void *);
void LoadSaveVarsFromBis(void *, CBinaryInputStream *);
void LoadLevelTableFromBrx(SW *, CBinaryInputStream *);
void LoadSwStringsFromBrx(SW *, CBinaryInputStream *);
void LoadSwBspFromBrx(SW *, CBinaryInputStream *);
void LoadOptionsFromBrx__FPvP18CBinaryInputStream(void *, CBinaryInputStream *);
void InitSwRootFrame(SW *);
void CreateSwSavePaths(SW *);
void UpdateSwFog(SW *);
void BuildClearGifs__FP2QWG4RGBAi(void *, RGBA, int);
void InitZpr__FP3ZPR3ZPKP2LO(ZPR_13DA18 *, int, int);
void InitIdHashTables_1ed3a8();
void ShutdownIdHashTables_1ed448();
void func_001EA9F0(SW *, ZPR_13DA18 *);
char *PchzFidName_14b690(char *);
void func_0020F5D0(int, CBinaryInputStream *);
void ReadSpliceBlock(SW *, int, CBinaryInputStream *);
void LoadShadersFromBrx(ZPR_13DA18 *, ZPR_13DA18 *, CBinaryInputStream *);
void LoadSwPzgraphFromBrx(SW *, CBinaryInputStream *);
void InitPloarray(PLOARRAY_13DA18 *);
void LoadSwObjectsFromBrx(void *, CBinaryInputStream *, PLOARRAY_13DA18 *);
void func_001EC7A0();
void CopyAb__FPvT0Ui(void *, void *, unsigned int);
LO *PloCloneLo(LO *, void *);
}
extern "C" char B_003DD040[];
extern "C" char B_003DD490[];
extern "C" char B_002DDF40[];
extern "C" char B_002DEDC0[];
extern "C" int B_003E1C34;
extern "C" char RO_002A4BD0[];
static inline void *PvAllocSw(int cb, int cbAlign = 0x10)
{
    ALLOCREQ req;
    req.cb = cb;
    req.cbAlign = cbAlign;
    return PvAllocSwImpl__Fi(&req);
}
static inline void *PvAllocSwClear(int cb, int cbAlign = 0x10)
{
    ALLOCREQ req;
    req.cb = cb;
    req.cbAlign = cbAlign;
    return PvAllocSwClearImpl__Fi(&req);
}
static inline void *PvAllocStack(int cb, int cbAlign = 0x10)
{
    ALLOCREQ req;
    req.cb = cb;
    req.cbAlign = cbAlign;
    return PvAllocStackImpl__Fi(&req);
}
extern "C" void LoadSwFromBrx(SW *psw, CBinaryInputStream *pbis)
{
    int iwl;
    StartupCatalog__Fv();
    int cwl = pbis->S16Read();
    psw->ccloneset = cwl;
    psw->acloneset = (CLONESET *)PvAllocSwClear(cwl * sizeof(CLONESET));
    LOGO_13DA18 logo;
    StartLoadingLogo(&logo);
    func_001C9090(&logo, RO_002A4BD0);
    for (iwl = 0; iwl < psw->ccloneset; iwl++) {
        CLONESET *pwl = &psw->acloneset[iwl];
        CBinaryInputStream_Read_thunk(pbis, 0x40, pwl->achName);
        pwl->fNoClone = pbis->S32Read();
        pwl->field_0x60 = pbis->S32Read();
        pwl->field_0x10 = pbis->S32Read();
        pwl->value = pbis->S32Read();
        pwl->cclone = pbis->S32Read();
        pwl->aoidClone = (int *)PvAllocSw(pwl->cclone * 4);
        memset(pwl->aoidClone, -1, pwl->cclone * 4);
    }
    LoadSndFromBrx(B_003DD040, pbis);
    LoadSaveVarsFromBis(&psw->savevars, pbis);
    LoadLevelTableFromBrx(psw, pbis);
    LoadSwStringsFromBrx(psw, pbis);
    LoadSwBspFromBrx(psw, pbis);
    LoadOptionsFromBrx__FPvP18CBinaryInputStream(B_003DD490, pbis);
    LoadOptionsFromBrx__FPvP18CBinaryInputStream(B_002DDF40, pbis);
    pbis->Align(0x10);
    InitSwRootFrame(psw);
    CreateSwSavePaths(psw);
    UpdateSwFog(psw);
    RGBA *prgbaClear = (RGBA *)&psw->field_0x3E00;
    if (psw->field_0x3E38)
        *(unsigned *)prgbaClear = 0x80000000;
    BuildClearGifs__FP2QWG4RGBAi(B_002DEDC0, *prgbaClear, 3);
    psw->pploPostLoadEnd = psw->pploPostLoadBegin = (LO **)PvAllocStack(0x10000);
    psw->adcb = (DCB *)PvAllocStack(0x800 * sizeof(DCB));
    psw->cdcb = 0;
    psw->aoptset = (OPTSET *)PvAllocStack(0x400 * OPTSET_SIZE);
    psw->coptset = 0;
    CStackFrame frame;
    ZPR_13DA18 zpr1;
    InitZpr__FP3ZPR3ZPKP2LO(&zpr1, 0x1800, 0x4000);
    InitIdHashTables_1ed3a8();
    ZPR_13DA18 zpr2;
    InitZpr__FP3ZPR3ZPKP2LO(&zpr2, 0x1000, 0x1800);
    func_001EA9F0(psw, &zpr1);
    for (iwl = 0; iwl < psw->ccloneset; iwl++) {
        CLONESET *pwl = &psw->acloneset[iwl];
        CFileLocation floc;
        func_001C9090(&logo, PchzFidName_14b690(pwl->achName));
        psw->field_0x3F10 = pwl->fNoClone == 0 ? iwl : -1;
        char ab[0x4040];
        CBinaryFileStream bis(0x403F, ab, 0);
        func_0020F5D0(1, pbis);
        B_003E1C34 = pbis->S32Read();
        ReadSpliceBlock(psw, pwl->field_0x10, pbis);
        LoadShadersFromBrx(&zpr1, &zpr2, pbis);
        LoadSwPzgraphFromBrx(psw, pbis);
        CStackFrame frameLoad;
        PLOARRAY_13DA18 ploarray;
        InitPloarray(&ploarray);
        LoadSwObjectsFromBrx(0, pbis, &ploarray);
        pbis->Align(0x10);
        PchzFidName_14b690(pwl->achName);
        func_001EC7A0();
        psw->pblockCur = 0;
        int cplo = ploarray.c;
        pwl->cpalo = cplo;
        pwl->apalo = (LO **)PvAllocSwClear(cplo * pwl->cclone * 4);
        CopyAb__FPvT0Ui(pwl->apalo, ploarray.aplo, pwl->cpalo * 4);
        LO **pplo = &pwl->apalo[pwl->cpalo];
        for (int iset = 1; iset < pwl->cclone; iset++)
            for (int iplo = 0; iplo < pwl->cpalo; iplo++)
                *pplo++ = PloCloneLo(pwl->apalo[iplo], 0);
        if (pwl->fNoClone)
            pwl->icloneFree++;
        else {
            for (int iplo = 0; iplo < pwl->cclone * pwl->cpalo; iplo++) {
                pwl->apalo[iplo]->Remove();
            }
        }
    }
    ShutdownIdHashTables_1ed448();
    psw->field_0x3F10 = -2;
    LoadSndBank(B_003DD040);
    func_001C9090(&logo, 0);
    StopLoadingLogo(&logo);
}
