#include "cmpeg.h"
extern "C" void snd_InitMovieSound(int, int, int, int, int);
extern "C" void CQueueOutputIop_Update(CQueueOutputIop *);
void CMpegAudio::Update()
{
    switch (state) {
    case 2:
        qData.CbDrain(qIop.cbFree, (CQueueOutput *)&qIop);
        if (qIop.cbFree == 0) {
            if (qIop.wfmt == 0x10)
                snd_InitMovieSound(qIop.pbIop, 0x1000, 0, qIop.rate, qIop.cChannel);
            else
                snd_InitMovieSound(qIop.pbIop, qIop.cbBuffer, qIop.pbIop, 0, 0);
            state = 3;
        }
        break;
    case 3: {
        CQueueOutputIop *piop = &qIop;
        CQueueOutputIop_Update(piop);
        qData.CbDrain(qIop.cbFree, (CQueueOutput *)piop);
        break;
    }
    }
}
