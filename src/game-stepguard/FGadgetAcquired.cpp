#include "sly2.h"
#include "cref.h"
#include "new_1d7780_api.h"
extern char RO_002A79A0[], RO_002A79A8[], RO_002A79B8[];
extern "C" {
int sprintf(char *, const char *, ...);
}
extern "C" int FGadgetAcquired(int gadget)
{
    if (gadget == -1)
        return 0;
    CRef ref;
    ref.m_tagk = TAGK_Nil;
    char name[0x20];
    sprintf(name, RO_002A79A0, gadget);
    ref = GetSaveValueByName(RO_002A79A8, RO_002A79B8, name, 0);
    return ref.m_tag.m_n;
}
