// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "alloc.h"
#include "bis.h"
#include "lo.h"
#include "cloneset.h"
#include "ploarray.h"
#include "zpr.h"
#include "sw.h"
struct RGBA {
    unsigned char r, g, b, a;
    RGBA(const RGBA &rgba) { *this = rgba; }
};
class CFileLocation {
public:
    int n0;
    int n4;
    int kind;
    char pad[0x110 - 0xC];
    CFileLocation() { kind = 2; Clear(); }
    void Clear();
};
#ifndef __mips__
/* host: the stream over a buffer is the class of bislayout.h, built and closed by its own functions */
void *CBinaryInputStream_ConstructFromBuffer(CBinaryFileStream *, int, sptr, int);
void CBinaryFileStream_Destructor(CBinaryFileStream *, s32);
class CStreamOverBuffer {
public:
    CBinaryFileStream stream;
    CStreamOverBuffer(int size, void *buffer, int grf) { CBinaryInputStream_ConstructFromBuffer(&stream, size, (sptr)buffer, grf); }
    ~CStreamOverBuffer() { CBinaryFileStream_Destructor(&stream, 0); }
};
#endif
class CStackFrame { public: CStackFrame(); ~CStackFrame(); };
struct LOGO_13DA18 { int n0; };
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
void InitZpr__FP3ZPR3ZPKP2LO(ZPR *, int, int);
void InitIdHashTables_1ed3a8();
void ShutdownIdHashTables_1ed448();
void func_001EA9F0(SW *, ZPR *);
char *PchzFidName_14b690(char *);
void func_0020F5D0(int, CBinaryInputStream *);
void ReadSpliceBlock(SW *, int, CBinaryInputStream *);
void LoadShadersFromBrx(ZPR *, ZPR *, CBinaryInputStream *);
void LoadSwPzgraphFromBrx(SW *, CBinaryInputStream *);
PLOARRAY *InitPloarray(PLOARRAY *);
void LoadSwObjectsFromBrx(void *, CBinaryInputStream *, PLOARRAY *);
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
        pwl->aoidClone = (s32 *)PvAllocSw(pwl->cclone * sizeof(s32));
        memset(pwl->aoidClone, -1, pwl->cclone * sizeof(s32));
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
    if (psw->field_0x3E38)
        *(unsigned *)&psw->field_0x3E00 = 0x80000000;
    BuildClearGifs__FP2QWG4RGBAi(B_002DEDC0, *(RGBA *)&psw->field_0x3E00, 3);
    psw->pploPostLoadEnd = psw->pploPostLoadBegin = (LO **)PvAllocStack(0x10000);
    psw->adcb = (DCB *)PvAllocStack(0x6000);
    psw->cdcb = 0;
    psw->aoptset = (OPTSET *)PvAllocStack(0x3000);
    psw->coptset = 0;
    CStackFrame frame;
    ZPR zpr1;
    InitZpr__FP3ZPR3ZPKP2LO(&zpr1, 0x1800, 0x4000);
    InitIdHashTables_1ed3a8();
    ZPR zpr2;
    InitZpr__FP3ZPR3ZPKP2LO(&zpr2, 0x1000, 0x1800);
    func_001EA9F0(psw, &zpr1);
    for (iwl = 0; iwl < psw->ccloneset; iwl++) {
        CLONESET *pwl = &psw->acloneset[iwl];
        CFileLocation floc;
        func_001C9090(&logo, PchzFidName_14b690(pwl->achName));
        psw->field_0x3F10 = pwl->fNoClone == 0 ? iwl : -1;
        char ab[0x4040];
#ifdef __mips__
        CBinaryFileStream bis(0x403F, ab, 0);
#else
        CStreamOverBuffer bis(0x403F, ab, 0);
#endif
        func_0020F5D0(1, pbis);
        B_003E1C34 = pbis->S32Read();
        ReadSpliceBlock(psw, pwl->field_0x10, pbis);
        LoadShadersFromBrx(&zpr1, &zpr2, pbis);
        LoadSwPzgraphFromBrx(psw, pbis);
        CStackFrame frameLoad;
        PLOARRAY ploarray;
        InitPloarray(&ploarray);
        LoadSwObjectsFromBrx(0, pbis, &ploarray);
        pbis->Align(0x10);
        PchzFidName_14b690(pwl->achName);
        func_001EC7A0();
        psw->pblockCur = 0;
        int cplo = ploarray.cplo;
        pwl->cpalo = cplo;
        pwl->apalo = (LO **)PvAllocSwClear(cplo * pwl->cclone * sizeof(LO *));
        CopyAb__FPvT0Ui(pwl->apalo, ploarray.aplo, pwl->cpalo * sizeof(LO *));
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
