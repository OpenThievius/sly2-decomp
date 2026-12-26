#include "sly2.h"
struct Cur { u8 unknown_0x0[0x40]; int obj; };
#include "asegmsg.h"
#include "goal.h"
#include "stepguard.h"
#include "goals.h"
extern "C" struct ASEGA *func_00209518(int);
extern "C" int Goal_FHandleMessage(GOALSTAND *, int, ASEGMSG *);
extern "C" int func_0017B690(GOALSTAND *goal, int type, ASEGMSG *msg)
{
    if (type == 9 && goal->state == 0 && ((Cur *)goal->pgoalChild)->obj != 0 && func_00209518(((Cur *)goal->pgoalChild)->obj) == msg->pasega) {
        switch (msg->event) {
        case 0x31:
            ((STEPGUARD *)goal->pstep)->field_0xF60 = 1;
            return 1;
        case 0x32:
            ((STEPGUARD *)goal->pstep)->field_0xF60 = 0;
            return 1;
        }
    }
    return Goal_FHandleMessage(goal, type, msg);
}
