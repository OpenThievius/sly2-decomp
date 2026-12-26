#include "sly2.h"
#include "jt.h"
#include "coin.h"
struct Rec { int a; int sid; int c; };
extern "C" {
extern char B_003DD490;
extern Rec D_002C3288[];
void *PpoSwFocusBase(void *);
int FIsBasicDerivedFrom(void *, int);
char *PchzStringFromId(void *, int);
char *strcpy(char *, const char *);
}
void func_00211420(char *pchzDest)
{
    int sid = -1;
    JT *pjt = (JT *)PpoSwFocusBase(&B_003DD490);
    if (pjt != 0) {
        if (FIsBasicDerivedFrom(pjt, 0x34)) {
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
