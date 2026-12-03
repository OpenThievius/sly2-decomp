struct SENSOR;
struct LO;
extern "C" void AddSensorLo(SENSOR *, LO *);
extern "C" void func_00153EF8(SENSOR *psensor, void *plo, LO *ploAdd)
{
    if (plo != ploAdd)
        AddSensorLo(psensor, ploAdd);
}
