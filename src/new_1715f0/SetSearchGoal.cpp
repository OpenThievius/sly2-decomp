#include "goals.h"
extern "C" void SetSearchGoal(GOALSEARCH *self, GOAL *goal) {
    GOAL *old = self->pgoalSearch;
    if (goal != old) {
        if (old != 0) {
            old->Slot2();
        }
        self->pgoalSearch = goal;
        if (goal != 0) {
            goal->OnAdd();
        }
        self->fChanged = 1;
    }
}
