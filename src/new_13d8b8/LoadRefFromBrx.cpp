extern "C" {
struct Ref_13E690 { int type; int value; };
Ref_13E690 *ConstructScriptValueQuadratic(Ref_13E690 *, float *);
Ref_13E690 *ConstructScriptValuePair(Ref_13E690 *, float *);
Ref_13E690 *ConstructScriptValueVector(Ref_13E690 *, float *);
float ReadBufferedFloat(int);
int ReadBufferedS16(int);
int ReadBufferedS32(int);
void SetTag__4CRef4TAGK(Ref_13E690 *, int);
unsigned int ReadBufferedU32(int);
int ReadBufferedU8(int);
Ref_13E690 *LoadRefFromBrx(Ref_13E690 *ref, unsigned int kind, int stream) {
    float values[4];
    int index;
    int flag;
    float *cursor;
    switch (kind) {
    case 0:
        flag = ReadBufferedU8(stream) != 0;
        ref->type = 0x17;
        ref->value = flag;
        break;
    case 5:
    case 6:
        ref->value = ReadBufferedS32(stream);
        ref->type = 0x15;
        break;
    case 1:
        *(float *)&ref->value = ReadBufferedFloat(stream);
        ref->type = 0x16;
        break;
    case 7: case 14: case 15: case 16: case 17: case 19: case 20: case 21: case 23:
        ref->value = ReadBufferedS16(stream);
        ref->type = 0x15;
        break;
    case 9:
        cursor = values;
        index = 2;
        do {
            index -= 1;
            *cursor = ReadBufferedFloat(stream);
            cursor += 1;
        } while (index >= 0);
        ConstructScriptValueQuadratic(ref, values);
        break;
    case 10:
        values[0] = ReadBufferedFloat(stream);
        values[1] = ReadBufferedFloat(stream);
        ConstructScriptValuePair(ref, values);
        break;
    case 2:
        cursor = values;
        index = 2;
        do {
            index -= 1;
            *cursor = ReadBufferedFloat(stream);
            cursor += 1;
        } while (index >= 0);
        ConstructScriptValueVector(ref, values);
        break;
    default:
        if (((int)(kind & 0xFFFF7FFF) >> 0xC) == 1) {
            ref->value = ReadBufferedU32(stream);
            ref->type = 0x15;
            break;
        }
        SetTag__4CRef4TAGK(ref, 0x24);
        break;
    }
    return ref;
}
}
