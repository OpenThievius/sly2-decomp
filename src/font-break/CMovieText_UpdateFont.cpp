#include "cmovietext.h"

static inline float ClampFloat(float value, float low, float high)
{
    if (value < low) return low;
    if (high < value) return high;
    return value;
}

extern "C" void CMovieText_UpdateFont(CMOVIETEXT *self)
{
    float scaled = self->baseMulColor.v.w * (1.0f / 127.0f);
    float red = self->baseAddColor.v.x + (float)self->color.r;
    float green = self->baseAddColor.v.y + (float)self->color.g;
    float blue = self->baseAddColor.v.z + (float)self->color.b;
    self->addColor.v.x = red < 255.0f ? red : 255.0f;
    self->addColor.v.y = green < 255.0f ? green : 255.0f;
    self->addColor.v.z = blue < 255.0f ? blue : 255.0f;
    self->addColor.v.w = self->baseAddColor.v.w;
    self->mulColor.v.x = self->baseMulColor.v.x;
    self->mulColor.v.y = self->baseMulColor.v.y;
    self->mulColor.v.z = self->baseMulColor.v.z;
    float alpha = scaled * (float)self->color.a;
    self->mulColor.v.w = ClampFloat(alpha, 0.0f, 1.0f);
}
