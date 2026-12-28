#include "sly2.h"
#ifdef __mips__
struct DCBOWNER { virtual void f0(void *); void g(void *); };
typedef void (DCBOWNER::*PMF)(void *);
struct ARGS { int oid; PMF pmf; };
extern "C" void *PloFindSwObject_thunk(void *, int, int, void *);
extern char g_sw[];
extern "C" void DcbCallOptionPlo(DCBOWNER *owner, ARGS *args)
{
    void *plo = PloFindSwObject_thunk(g_sw, 4, args->oid, owner);
    (owner->*(args->pmf))(plo);
}
#else
/* The host form: the deferred call LoadOptionFromBrx queues for an object option (otyp 0x2000 kind): the oid and the record's
   setter as the shared PMF (include/pmf.h), called as a plain function with the owner plus delta and the object found (a virtual PMF traps). */
#include "eopid.h"
struct ARGS { int oid; PMF pmf; };
struct LO;
struct SW;
extern "C" LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
extern char g_sw[];
extern "C" void DcbCallOptionPlo(void *owner, ARGS *args)
{
    void *plo = PloFindSwObject_thunk((SW *)g_sw, 4, args->oid, (LO *)owner);
    ((void (*)(void *, void *))PfnFromPmf(&args->pmf))(PvThisFromPmf(&args->pmf, owner), plo);
}
#endif
