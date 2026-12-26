#include "types.h"
#include "vu0inline.h"
#include "ps2inline.h"
extern "C" {
struct VT_20BD88 { char pad[0x18]; short delta; short unused; void (*fn)(char *, char *, int, float, float); };
struct OBJ_20BD88 { VT_20BD88 *vt; };
char *PchnFindAseg(int, int, int, int);
float *PeaFindAsegLabel(int, int);
int PloFindSwObject_thunk(void *, int, int, int);
extern char B_003DD490;
void LoadJumpAnim(char *jumpAnim, int owner) {
    char positions[0x30] __attribute__((aligned(16)));
    if ((*(int *)(jumpAnim + 0x30) == 0) && ((*(int *)(jumpAnim + 4) != 0) || (*(int *)(jumpAnim + 4) = PloFindSwObject_thunk(&B_003DD490, 4, *(int *)jumpAnim, owner), (*(int *)(jumpAnim + 4) != 0)))) {
        float *label_a = PeaFindAsegLabel(*(int *)(jumpAnim + 4), 0x22);
        if (label_a != 0) {
            float *label_b = PeaFindAsegLabel(*(int *)(jumpAnim + 4), 0x23);
            if (label_b != 0) {
                float *label_c = PeaFindAsegLabel(*(int *)(jumpAnim + 4), 0x24);
                if (label_c != 0) {
                    float value_a = *label_a;
                    *(float *)(jumpAnim + 8) = value_a;
                    float value_b = *label_b;
                    *(float *)(jumpAnim + 0xC) = value_b;
                    float value_c = *label_c;
                    *(float *)(jumpAnim + 0x10) = value_c;
                    *(float *)(jumpAnim + 0x18) = value_c - value_b;
                    *(float *)(jumpAnim + 0x14) = value_c - value_a;
                    char *aseg = PchnFindAseg(*(int *)(jumpAnim + 4), owner, 1, 1);
                    if (aseg != 0) {
                        OBJ_20BD88 *obj = *(OBJ_20BD88 **)(aseg + 4);
                        obj->vt->fn((char *)obj + obj->vt->delta, positions, 0, *(float *)(jumpAnim + 8), 1.0f);
                        OBJ_20BD88 *obj2 = *(OBJ_20BD88 **)(aseg + 4);
                        obj2->vt->fn((char *)obj2 + obj2->vt->delta, positions + 0x10, 0, *(float *)(jumpAnim + 0x10), 1.0f);
                        float start = *(float *)(jumpAnim + 8);
                        float finish = *(float *)(jumpAnim + 0x10);
                        QW lengthLane = SqrtX(SquaredLengthXy(VectorSub(*(QW *)positions, *(QW *)(positions + 0x10))));
                        float half = (finish - start) * 0.5f;
                        StoreLaneXWord(jumpAnim + 0x1C, lengthLane);
                        OBJ_20BD88 *obj3 = *(OBJ_20BD88 **)(aseg + 4);
                        obj3->vt->fn((char *)obj3 + obj3->vt->delta, positions + 0x20, 0, start + half, 1.0f);
                        char *tail = jumpAnim + 0x20;
                        *(int *)(jumpAnim + 0x20) = 0;
                        *(int *)(tail + 4) = 0;
                        float zEnd = *(float *)(positions + 0x28);
                        float zStart = *(float *)(positions + 8);
                        *(float *)(tail + 8) = (zStart - zEnd) / (half * half * 0.5f);
                    }
                    *(int *)(jumpAnim + 0x30) = 1;
                }
            }
        }
    }
}
}
