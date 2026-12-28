#include "types.h"
#include "mpeg.h"
struct Request { int zero; const char *value; };
extern "C" {
s32 func_0024B670(void *, Request *);
void _ErrMessage(const char *);
void _Error(MPEGDEC *decoder, const char *message) {
    MPEGHANDLE *handle = decoder->handle;
    if (handle != 0 && decoder != 0 && decoder->field_0xC != 0) {
        Request request;
        request.zero = 0;
        request.value = message;
        func_0024B670(handle, &request);
        return;
    }
    _ErrMessage(message);
}
}
