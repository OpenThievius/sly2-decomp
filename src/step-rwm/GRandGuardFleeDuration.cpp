extern "C" float GRandInRange(float low, float high);
extern "C" float GRandGuardFleeDuration(void *pguard)
{
    return GRandInRange(5.0f, 7.0f);
}
