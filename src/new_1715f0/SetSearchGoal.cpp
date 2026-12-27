#include "goals.h"
extern "C" void SetSearchGoal(GOALSEARCH *search, GOAL *goal) {
    GOAL *old = search->pgoalSearch;
    if (goal != old) {
        if (old)
            old->Slot2();
        search->pgoalSearch = goal;
        if (goal)
            goal->OnAdd();
        search->fChanged = 1;
    }
}
