struct LO;
struct STEPGUARD;
int AddGuardSensedObject(struct STEPGUARD *guard, struct LO *plo, int append);

void AddGuardSensedObject_thunk(struct STEPGUARD *guard, struct LO *plo) {
    AddGuardSensedObject(guard, plo, 0);
}
