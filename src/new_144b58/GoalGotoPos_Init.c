#include "types.h"
struct GOAL;
struct Object { u8 unknown_0x0[0x34]; float field34; int field38; float field3C; };
struct GOAL;
void Goal_Init(struct GOAL *pgoal);
void GoalGotoPos_Init(struct Object *object) {
    Goal_Init((struct GOAL *)object);
    object->field34 = 40.0f;
    object->field38 = 1;
    object->field3C = 1.0f;
}
