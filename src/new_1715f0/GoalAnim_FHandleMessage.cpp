#include "sly2.h"
#include "goal.h"
#include "stepguard.h"
#include "goals.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vectorquad.h"
#include "so_api.h"
#include "types.h"
/* the guard's vtable, as far as its Slot35 entry */
struct SLOT35VTABLE { u8 unknown_0x0[0x118]; short delta; short index; void (*fn)(char *, QW); };
struct SLOT35GUARDVIEW { u8 unknown_0x0[0xC]; SLOT35VTABLE *pvtable; };

struct ASEGA;

/* The data of an animation event message (message 9): who it came from, a float argument and the event id. */
struct ANIMEVENTMSG {
    /* 0x0 */ ASEGA *sender; /* compared with the goal's animation (PasegaFromAnimref) */
    /* 0x4 */ f32 arg;      /* event 0x15E: the time VelLoFromAsega takes */
    /* 0x8 */ s32 event;    /* the event id */
};
extern "C" {
ASEGA *PasegaFromAnimref(ANIMREF *pref);
struct GUARDHEADING;
void HoldGuardHeading(struct GUARDHEADING *pheading, struct GOAL *pgoal);
struct GUARDHEADING;
void ReleaseGuardHeading(struct GUARDHEADING *pheading, struct GOAL *pgoal);
void Goal_MarkActive(GOAL *);
void Goal_MarkInactive(GOAL *);
int FSoDescendsFrom(SO *pso, SO *psoTarget);
QW VelLoFromAsega(float t, void *plo, ASEGA *asega);
struct GOAL *FindStepGoal(struct STEPGUARD *pguard, s32 type);
struct SW;
PO *PpoSwFocusBase(SW *psw);
void StartPadRecordPattern(JOY *joy, s32 rumk, f32 duration);
struct CM;
void JoltCm(CM *pcm, int nJolt);
extern char g_cm[];
extern char g_joy[];
extern char g_sw[];
extern PO *g_2f7900;
int GoalAnim_FHandleMessage(GOALANIM *goal, int message, ANIMEVENTMSG *data) {
    if (message == 9) {
        ANIMREF *animref = goal->panimref;
        if (animref) {
            ASEGA *sender = PasegaFromAnimref(animref);
            if (sender == data->sender) {
                switch (data->event) {
                case 0x15E: {
                    QW vel = VelLoFromAsega(data->arg, GOAL_GUARD(goal), sender);
                    VECTORQUAD scale;
                    scale.q = VectorFromFloat(-1.0f);
                    GOAL_GUARD(goal)->velGoal = VectorScaleX(vel, scale.q);
                    /* Slot35 called by hand, the vtable and the heading rows read before the velocity is turned */
                    STEPGUARD *pguard = GOAL_GUARD(goal);
                    SLOT35VTABLE *pvtable = ((SLOT35GUARDVIEW *)pguard)->pvtable;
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
                    HoldGuardHeading(&GOAL_GUARD(goal)->heading, goal);
                    return 1;
                case 0x26:
                    ReleaseGuardHeading(&GOAL_GUARD(goal)->heading, goal);
                    return 1;
                case 0x29:
                    GOAL_GUARD(goal)->fLock = 1;
                    return 1;
                case 0x2A:
                    GOAL_GUARD(goal)->fLock = 0;
                    return 1;
                case 0x27:
                    Goal_MarkActive(goal);
                    return 1;
                case 0x28:
                    Goal_MarkInactive(goal);
                    return 1;
                case 0x2F: {
                    GOALNOTICE *notice = (GOALNOTICE *)FindStepGoal(GOAL_GUARD(goal), GOALCID_Notice);
                    if (notice) {
                        if ((PO *)notice->ptarget == PpoSwFocusBase((SW *)g_sw))
                            StartPadRecordPattern((JOY *)g_joy, 8, 1.0f);
                    }
                    return 0;
                }
                case 0x34:
                case 0x35: {
                    PO *focus = PpoSwFocusBase((SW *)g_sw);
                    GOALHIT *hit = (GOALHIT *)FindStepGoal(GOAL_GUARD(goal), GOALCID_Hit);
                    if (hit != 0 && FSoDescendsFrom((SO *)hit->args.arg, focus) != 0) {
                        if (focus == g_2f7900) {
                            int event = data->event;
                            if (event != 0x34) {
                                if (event == 0x35) JoltCm((CM *)g_cm, 0);
                            } else {
                                StartPadRecordPattern((JOY *)g_joy, 3, 0.15f);
                            }
                        }
                    }
                    return 0;
                }
                case 0x36:
                    SetSoImpactKind(GOAL_GUARD(goal), 2);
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
