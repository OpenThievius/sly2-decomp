#include "sly2.h"
#include "jt.h"
#include "coin.h"
#include "sw.h"
/* an entry of g_alootrow, indexed by a coin's lootkc */
struct LOOTTEXT { int field_0x0; int sid; int field_0x8; };
extern "C" {
extern SW g_sw;
extern LOOTTEXT g_alootrow[];
struct PO;
PO *PpoSwFocusBase(SW *psw);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
char *PchzStringFromId(SW *, int);
char *strcpy(char *destination, const char *source);
}
extern "C" void BindTextCarriedName(char *pchzDest)
{
    int sid = -1;
    JT *pjt = (JT *)PpoSwFocusBase(&g_sw);
    if (pjt != 0) {
        if (FIsBasicDerivedFrom(pjt, CID_JT)) {
            COIN *pcarried = (COIN *)pjt->pcarried;
            if (pcarried != 0) {
                int kind = pjt->attachKind;
                if (kind == 0xC) {
                    if (FIsBasicDerivedFrom(pcarried, 0x5E))
                        sid = g_alootrow[pcarried->cur->lootkc].sid;
                    else if (FIsBasicDerivedFrom(pcarried, 0x5C))
                        sid = pcarried->field_0x224;
                    else
                        sid = pjt->sidDefault;
                }
            }
        }
    }
    if (sid != -1)
        strcpy(pchzDest, PchzStringFromId(&g_sw, sid));
    else
        *pchzDest = 0;
}
