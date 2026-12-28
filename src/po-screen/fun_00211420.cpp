#include "sly2.h"
#include "jt.h"
#include "coin.h"
#include "sw.h"
/* an entry of D_002C3288, indexed by a coin's lootkc */
struct LOOTTEXT { int field_0x0; int sid; int field_0x8; };
extern "C" {
extern SW B_003DD490;
extern LOOTTEXT D_002C3288[];
struct PO;
PO *PpoSwFocusBase(SW *psw);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
char *PchzStringFromId(SW *, int);
char *strcpy(char *destination, const char *source);
}
extern "C" void func_00211420(char *pchzDest)
{
    int sid = -1;
    JT *pjt = (JT *)PpoSwFocusBase(&B_003DD490);
    if (pjt != 0) {
        if (FIsBasicDerivedFrom(pjt, CID_JT)) {
            COIN *pcarried = (COIN *)pjt->pcarried;
            if (pcarried != 0) {
                int kind = pjt->attachKind;
                if (kind == 0xC) {
                    if (FIsBasicDerivedFrom(pcarried, 0x5E))
                        sid = D_002C3288[pcarried->cur->lootkc].sid;
                    else if (FIsBasicDerivedFrom(pcarried, 0x5C))
                        sid = pcarried->field_0x224;
                    else
                        sid = pjt->sidDefault;
                }
            }
        }
    }
    if (sid != -1)
        strcpy(pchzDest, PchzStringFromId(&B_003DD490, sid));
    else
        *pchzDest = 0;
}
