/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_SDK_API_H
#define SLY2_SDK_API_H
#include "types.h"

/* the first argument of every command the game sends the sound driver (func_00233048, func_00233088, func_002330D0, func_00233130) */
#define SNDDRV_ID 0x524B5553

struct AlarmSlot;
struct MPEGDEC;
struct UNPACKEDDOUBLE;
struct UNPACKEDFLOAT;

extern "C" {
int __fixdfsi(double a);
double __floatsidf(int a);
float fabsf(float x);
float fmodf(float x, float y);
void func_00233088(int a0, int a1, int a2, int a3, int a4, int a5, int a6);
s32 func_00237B50(int request);
void func_00237B80();
int func_00237BD8();
s32 func_0023DC18(UNPACKEDDOUBLE* a, UNPACKEDDOUBLE* b);
double func_0023DF70(int cls, u32 sign, int exp, u64 frac);
f32 func_0023DFF8(UNPACKEDFLOAT* p);
void func_0023E108(float* arg, UNPACKEDFLOAT* dst);
float func_0023E260(int cls, u32 sign, int exp, u32 frac);
void func_00241A30(void);
void func_00250A38(MPEGDEC *decoder, int index);
double pow(double x, double y);
s32 sceCdGetError(void);
int sceMcSync(int mode, int *command, int *result);
void snd_SetMasterVolume(int a0, int a1);
int snd_StreamSafeCdSync(int);
}

extern "C" AlarmSlot *func_00239EF0(AlarmSlot *node);

#ifdef __cplusplus
/* Functions that several sources call. */
struct DMACHANNEL;
struct FILESLOT;

extern "C" {
double __adddf3(double a, double b);
double __muldf3(double a, double b);
double __subdf3(double a, double b);
int dpcmp(double a, double b);
struct FILESLOT *func_002376D0(unsigned int index);
int func_00237EA8(const char *path, int flags, ...);
u32 func_0023E1C8(float a);
void func_00241728(DMACHANNEL *channel, void *tagAddress);
void func_00252390(void *pdecoder, int cbit);
int sceMcGetDir(int port, int slot, const char *name, int offset, int maxEntries, void *table);
}
#endif

#endif
