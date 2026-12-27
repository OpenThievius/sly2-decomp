extern "C" {
int FFloatsNear(float, float, float);
}
/* The line y = intercept + slope * x through two points; flat at y0 when x0 and x1 coincide */
extern "C" void FitLinearFunction__FffffPfT4(float x0, float y0, float x1, float y1, float *pIntercept, float *pSlope)
{
    float epsilon = 0.0001f;
    if (FFloatsNear(x0, x1, epsilon) != 0) {
        *pSlope = 0.0f;
        *pIntercept = y0;
    } else {
        float slope = (y1 - y0) / (x1 - x0);
        *pSlope = slope;
        *pIntercept = y0 - slope * x0;
    }
}
