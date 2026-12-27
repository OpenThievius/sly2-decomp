#include "types.h"
#include "eopid.h"
extern "C" {
void LoadOptionFromBrx(void *, EOPID *, unsigned int, void *);
int ReadBufferedS16(void *);
extern EOPID D_002AC880[];
/* reads option numbers until a negative one and loads each of those options of pvObject */
void LoadOptionsFromBrx__FPvP14BufferedStream(void *pvObject, void *pbis) {
    int ieopid;
    while ((ieopid = ReadBufferedS16(pbis)) >= 0) {
        EOPID *peopid = &D_002AC880[ieopid];
        LoadOptionFromBrx(pvObject, peopid, peopid->grfeopid & 0x2580, pbis);
    }
}
}
