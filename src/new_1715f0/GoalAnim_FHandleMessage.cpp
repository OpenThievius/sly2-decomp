#include "sly2.h"
#include "goal.h"
#include "stepguard.h"
#include "goals.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vectorquad.h"
/* the guard's vtable, as far as its Slot35 entry */
struct SLOT35VTABLE { u8 unknown_0x0[0x118]; short delta; short index; void (*fn)(char *, QW); };
struct GUARDVTABLEVIEW { u8 unknown_0x0[0xC]; SLOT35VTABLE *pvtable; };

/* The data of an animation event message (message 9): who it came from, a float argument and the event id. */
struct ANIMEVENTMSG {
    /* 0x0 */ s32 sender;   /* compared with func_00209518's id of the goal's animation */
    /* 0x4 */ f32 arg;      /* event 0x15E: the time func_00204E38 takes */
    /* 0x8 */ s32 event;    /* the event id */
};
extern "C" {
int func_00209518(ANIMREF *);
struct GUARDHEADING;
void func_002097C8(struct GUARDHEADING *pheading, struct GOAL *pgoal);
struct GUARDHEADING;
void func_002097D8(struct GUARDHEADING *pheading, struct GOAL *pgoal);
void func_001EEFC0(GOAL *, int);
void func_001EF038(GOAL *, int);
int func_001A6AF8(SO *pso, SO *psoTarget);
QW func_00204E38(STEPGUARD *, int, float);
void func_001F7A68(STEPGUARD *, int);
GOAL *func_00205458(STEPGUARD *, int);
struct SW;
PO *PpoSwFocusBase(SW *psw);
void StartPadRecordPattern(JOY *joy, s32 rumk, f32 duration);
struct CM;
void JoltCm(CM *pcm, int nJolt);
extern char B_002DDF40[];
extern char B_002DFC00[];
extern char B_003DD490[];
extern PO *g_2f7900;
int GoalAnim_FHandleMessage(GOALANIM *goal, int message, ANIMEVENTMSG *data) {
    if (message == 9) {
        ANIMREF *animref = goal->panimref;
        if (animref) {
            int sender = func_00209518(animref);
            if (sender == data->sender) {
                switch (data->event) {
                case 0x15E: {
                    QW vel = func_00204E38(GOAL_GUARD(goal), sender, data->arg);
                    VECTORQUAD scale;
                    scale.q = VectorFromFloat(-1.0f);
                    GOAL_GUARD(goal)->velGoal = VectorScaleX(vel, scale.q);
                    /* Slot35 called by hand, the vtable and the heading rows read before the velocity is turned */
                    STEPGUARD *pguard = GOAL_GUARD(goal);
                    SLOT35VTABLE *pvtable = ((GUARDVTABLEVIEW *)pguard)->pvtable;
                    QW *rows = (QW *)&pguard->matHeading;
                    QW row0 = rows[0];
                    QW row1 = rows[1];
                    QW row2 = rows[2];
                    char *self = (char *)pguard + pvtable->delta;
                    void (*fn)(char *, QW) = pvtable->fn;
                    QW world = TransformVector(vel, row0, row1, row2);
                    fn(self, world);
                    return 1;
                }
                case 0x25:
                    func_002097C8(&GOAL_GUARD(goal)->heading, goal);
                    return 1;
                case 0x26:
                    func_002097D8(&GOAL_GUARD(goal)->heading, goal);
                    return 1;
                case 0x29:
                    GOAL_GUARD(goal)->fLock = 1;
                    return 1;
                case 0x2A:
                    GOAL_GUARD(goal)->fLock = 0;
                    return 1;
                case 0x27:
                    func_001EEFC0(goal, sender);
                    return 1;
                case 0x28:
                    func_001EF038(goal, sender);
                    return 1;
                case 0x2F: {
                    GOALNOTICE *notice = (GOALNOTICE *)func_00205458(GOAL_GUARD(goal), GOALCID_Notice);
                    if (notice) {
                        if ((PO *)notice->ptarget == PpoSwFocusBase((SW *)B_003DD490))
                            StartPadRecordPattern((JOY *)B_002DFC00, 8, 1.0f);
                    }
                    return 0;
                }
                case 0x34:
                case 0x35: {
                    PO *focus = PpoSwFocusBase((SW *)B_003DD490);
                    GOALHIT *hit = (GOALHIT *)func_00205458(GOAL_GUARD(goal), GOALCID_Hit);
                    if (hit != 0 && func_001A6AF8((SO *)hit->args.arg, focus) != 0) {
                        if (focus == g_2f7900) {
                            int event = data->event;
                            if (event != 0x34) {
                                if (event == 0x35) JoltCm((CM *)B_002DDF40, 0);
                            } else {
                                StartPadRecordPattern((JOY *)B_002DFC00, 3, 0.15f);
                            }
                        }
                    }
                    return 0;
                }
                case 0x36:
                    func_001F7A68(GOAL_GUARD(goal), 2);
                    return 0;
                default:
                    return 0;
                }
            }
        }
    }
    return 0;
}
}
