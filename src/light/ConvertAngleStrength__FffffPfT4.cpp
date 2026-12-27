extern "C" float cosf(float);
void FitLinearFunction__FffffPfT4(float, float, float, float, float *, float *);

/* Fits du and ru so du + ru * u gives each strength (0 to 255) at the u = cos + cos^3 of half its angle (degrees, the full width) */
void ConvertAngleStrength__FffffPfT4(float deg0, float g0, float deg1, float g1, float *pdu, float *pru)
{
    float cos0 = cosf(deg0 * 0.008726647f);
    float u0 = cos0 + cos0 * cos0 * cos0;
    float cos1 = cosf(deg1 * 0.008726647f);
    FitLinearFunction__FffffPfT4(u0, g0 * 0.003921569f, cos1 + cos1 * cos1 * cos1, g1 * 0.003921569f, pdu, pru);
}
