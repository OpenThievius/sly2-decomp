extern "C" {
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
extern int g_acidGuardSpecial[];
int FIsGuardSpecialClass(int pbasic) {
    for (unsigned i = 0; i < 5; i++) {
        if (FIsBasicDerivedFrom((BASIC *)pbasic, g_acidGuardSpecial[i]) != 0)
            return 1;
    }
    return 0;
}
}
