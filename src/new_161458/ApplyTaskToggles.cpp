#include "sly2.h"
#include "sw.h"
#include "tasktoggle.h"
#include "lo.h"
#include "swfind.h"
struct S8 { char b[8]; };
struct S16 { char b[16]; };
extern "C" SW B_003DD490;
extern "C" char RO_002A5220;
extern "C" char RO_002A5228;
extern "C" int GrfOfState(int state);
extern "C" int GrfOfStates(int count, int *states);
extern "C" int IdCurrentLevel(void);
extern "C" void ApplyTaskToggles(void *owner, int state, int count, TASKTOGGLE *toggles)
{
    unsigned grfThis = GrfOfState(state);
    unsigned grfGroup;
    if (state == 4 || state == 5) {
        int states[2];
        *(S8 *)states = *(S8 *)&RO_002A5220;
        grfGroup = GrfOfStates(2, states);
    } else {
        int states[4];
        *(S16 *)states = *(S16 *)&RO_002A5228;
        grfGroup = GrfOfStates(4, states);
    }
    for (int index = 0; index < count; index++) {
        TASKTOGGLE *toggle = &toggles[index];
        if ((toggle->grfState & grfGroup) == 0)
            continue;
        if (toggle->levelRow != -1 && toggle->levelRow != IdCurrentLevel())
            continue;
        LO *ploParent = PloFindSwObject_thunk(&B_003DD490, 5, toggle->oidParent, 0);
        LO *plo = PloFindSwObject_thunk(&B_003DD490, ploParent ? 4 : 5, toggle->oid, ploParent);
        if (plo) {
            if ((toggle->grfState & grfThis) != 0)
                plo->Add();
            else
                plo->Remove();
        }
    }
}
