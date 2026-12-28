#include "so.h"
#include "sw.h"
#include "oxa.h"
extern "C" {
extern SW g_sw;
SO *func_001F2798(SO *);
int CploFindSwObjectsByClass(SW *psw, int grffso, int cid, LO *ploContext, int cploMax, LO **aplo);
void AddSoGeomsToOxa(SO *);
void RecalcSwOxfFilterForObject(SW *world, SO *object);
void func_001F5078(SO *);
}
void RecalcSoLocked(SO *pso)
{
    if (((pso->grfo >> 60) & 1) == 0) return;
    SO *apso[64];
    if ((OXA *)func_001F2798(pso) != (OXA *)pso->poxa->owner) {
        int count = CploFindSwObjectsByClass(&g_sw, 1, CID_SO, pso, 64, (LO **)apso);
        for (int index = 0; index < count; index++) {
            SO *member = apso[index];
            if (member->poxa == 0) continue;
            SO *root = func_001F2798(member);
            if (root == member->poxa->owner) continue;
            RemoveSoGeomsFromOxa(member);
            if (root->poxa == 0) {
                root->poxa = root->PoxaAlloc();
                RecalcSwOxfFilterForObject(&g_sw, root);
            }
            member->poxa = root->poxa;
            AddSoGeomsToOxa(member);
        }
    }
    RecalcSwOxfFilterForObject(&g_sw, pso);
    func_001F5078(pso);
}
