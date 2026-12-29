#include "clq.h"
#include "mount.h"
#include "matrix3q.h"
extern "C" QW g_2a2dc0;
extern "C" QW g_2a2dd0;
extern "C" char g_smpMountMatrix[];
extern "C" CLQ D_002BE810;
extern "C" MATRIX3Q LoadRotateMatrixRad(float, QW);
extern "C" void AccelSoTowardMatSmooth__FP2SOfP7MATRIX3P3SMP(MOUNT *, MATRIX3Q *, void *);
extern "C" void AccelSoTowardPosSpring(SO *pso, QW posTarget, CLQ *pclqPos, QW vTarget, CLQ *pclqV);
extern "C" void Mount_AccelToward(MOUNT *mount)
{
    if (mount->state != 3) {
        MATRIX3Q copy;
        MATRIX3Q mat = LoadRotateMatrixRad(mount->radStick, g_2a2dc0);
        copy = mat;
        AccelSoTowardMatSmooth__FP2SOfP7MATRIX3P3SMP(mount, &copy, g_smpMountMatrix);
        AccelSoTowardPosSpring(mount, g_2a2dd0, 0, mount->vecStick, &D_002BE810);
    }
}
