#include "types.h"
#include "guardspawner.h"
#include "grfentry.h"
#include "alloc.h"
struct SCRIPT;
struct SW;
/* the script object made for a kind-1 spawn point */
struct SCRIPTOBJ { u8 unknown_0x0[0x54]; void *data; };
extern "C" SW g_sw;
struct LO;
extern "C" void PostLoLoad(LO *plo);
extern "C" LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
struct LO;
struct SO;
extern "C" LO *PloNew(int cid, SO *paloParent, int oid, int isplice);
extern "C" void AddScriptRun(SCRIPT *script, int oid, int field_0x8, int field_0xC);
extern "C" void *AllocateZeroedFrontMemory(ALLOCREQ *request);
extern "C" void SetAloFreezeMode(LO *plo, int freezeMode);
extern "C" void PostGuardSpawnerLoad(GUARDSPAWNER *spawner)
{
    ALLOCREQ req;
    PostLoLoad(spawner);
    for (int ipoint = 0; ipoint < spawner->count; ipoint++) {
        GUARDSPAWNPOINT *point = &spawner->points[ipoint];
        switch (point->kind) {
        case 1: {
            point->plo = (LO *)PloFindSwObject_thunk(&g_sw, 5, point->oid, 0);
            void *pscript = PloNew(0x71, 0, 0x2CB, -1);
            AddScriptRun((SCRIPT *)pscript, point->oid, 1, -1);
            void *data = ((SCRIPTOBJ *)pscript)->data;
            point->ploAux = pscript;
            point->auxData = data;
            break;
        }
        case 0:
        case 2:
            point->plo = (LO *)PloFindSwObject_thunk(&g_sw, 5, point->oid, 0);
            break;
        }
    }
    req.cb = spawner->cSlotMax * sizeof(GUARDSPAWNSLOT);
    req.cbAlign = 0x10;
    spawner->slots = (GUARDSPAWNSLOT *)AllocateZeroedFrontMemory(&req);
    SetAloFreezeMode(spawner, 1);
    unsigned flags = spawner->grfSw;
    if (!(flags & 1)) {
        spawner->pgrfentry->grf |= 2;
    } else {
        spawner->grfSw = flags | 2;
    }
}
