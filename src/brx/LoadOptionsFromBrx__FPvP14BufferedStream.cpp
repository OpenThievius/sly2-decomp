#include "types.h"
#include "eopid.h"
struct BASIC;
class BufferedStream;
extern "C" {
void LoadOptionFromBrx(BASIC *const pbasic, EOPID *peopid, unsigned int grfopt, BufferedStream *pbis);
int ReadBufferedS16(BufferedStream *stream);
extern EOPID D_002AC880[];
/* reads option numbers until a negative one and loads each of those options of pvObject */
void LoadOptionsFromBrx__FPvP14BufferedStream(BASIC *pvObject, BufferedStream *pbis) {
    int ieopid;
    while ((ieopid = ReadBufferedS16(pbis)) >= 0) {
        EOPID *peopid = &D_002AC880[ieopid];
        LoadOptionFromBrx(pvObject, peopid, peopid->grfeopid & 0x2580, pbis);
    }
}
}
