// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2D7468-0X2D77D8 (piece data/rip_1cde70_2d7468), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern "C" void HandleEffectImpact();
extern "C" void HandleTumblingEffectImpact();
extern "C" void HandleEffectContact();
extern "C" void HandleSpinningEffectImpact();
extern "C" void InitRisingEffect();
extern "C" void InitFallingEffect();
extern "C" void InitFacingEffect();
extern "C" void InitDelayedEffect();
extern "C" void InitEffect();
extern "C" void InitCameraSpaceEffect();
extern "C" void OnRipRemoveNop();
extern "C" void CopyFallingEffectImpactShape();
extern "C" void CopyEffectSourceIds();
struct EMITB;
struct LEAF;
void PostLeafEmit(LEAF *effect, EMITB *record);
extern "C" void ResolveEffectTarget();
struct SHRAPNEL;
void PostShrapnelEmit(SHRAPNEL *effect, EMITB *record);
extern "C" void MoveDriftingEffect();
extern "C" void MoveFacingEffect();
extern "C" void MoveTumblingEffect();
extern "C" void MoveDelayedEffect();
extern "C" void MoveEffect();
struct SMACK;
void ProjectSmackTransform(SMACK *effect, float dt);
extern "C" void DrawProjectileEffect();
extern "C" void DrawFacingEffect();
extern "C" void DrawDelayedEffect();
extern "C" void DrawSpinningEffect();
extern "C" void DrawEffect();
extern "C" void DrawCameraSpaceEffect();
extern "C" void DrawHitMarkEffect();
extern "C" void EndEffectWithImpactOnExit();
extern "C" void EndEffectWithImpact();
extern "C" void EndEffect();
struct MATCH;
void UpdateMatch(MATCH *effect, float dt);
extern "C" void SendEffectMessagesAtRate();
struct RIP;
void UpdateRip(RIP *effect, float dt);
extern "C" void RunEffectEndCallback();
extern "C" void UpdateStuck__FP5STUCKf();
extern "C" void func_001CE9B8();

// data-ok: retail's bytes at 0X2D7468
void *g_vtableEffect[20] = {0, 0, 0, (void *)InitEffect, 0, (void *)ResolveEffectTarget, 0, (void *)OnRipRemoveNop, 0, (void *)MoveEffect, 0, (void *)SendEffectMessagesAtRate, 0, (void *)DrawEffect, 0, (void *)EndEffect, 0, (void *)HandleEffectContact, 0, 0};

// data-ok: retail's bytes at 0X2D74B8
void *g_vtableTumblingEffect[20] = {0, 0, 0, (void *)InitEffect, 0, (void *)PostLeafEmit, 0, (void *)OnRipRemoveNop, 0, (void *)MoveTumblingEffect, 0, (void *)UpdateRip, 0, (void *)DrawEffect, 0, (void *)EndEffect, 0, (void *)HandleTumblingEffectImpact, 0, 0};

// data-ok: retail's bytes at 0X2D7508
void *g_vtableRisingEffect[20] = {0, 0, 0, (void *)InitRisingEffect, 0, (void *)func_001CE9B8, 0, (void *)OnRipRemoveNop, 0, (void *)MoveDriftingEffect, 0, (void *)UpdateRip, 0, (void *)DrawEffect, 0, (void *)EndEffectWithImpactOnExit, 0, (void *)HandleEffectContact, 0, 0};

// data-ok: retail's bytes at 0X2D7558
void *g_vtableFallingEffect[20] = {0, 0, 0, (void *)InitFallingEffect, 0, (void *)CopyFallingEffectImpactShape, 0, (void *)OnRipRemoveNop, 0, (void *)MoveEffect, 0, (void *)UpdateRip, 0, (void *)DrawEffect, 0, (void *)EndEffectWithImpact, 0, (void *)HandleEffectContact, 0, 0};

// data-ok: retail's bytes at 0X2D75A8
void *g_vtableCameraSpaceEffect[20] = {0, 0, 0, (void *)InitCameraSpaceEffect, 0, (void *)func_001CE9B8, 0, (void *)OnRipRemoveNop, 0, (void *)ProjectSmackTransform, 0, (void *)RunEffectEndCallback, 0, (void *)DrawCameraSpaceEffect, 0, (void *)EndEffect, 0, (void *)HandleEffectContact, 0, 0};

// data-ok: retail's bytes at 0X2D75F8
void *g_vtableFacingEffect[20] = {0, 0, 0, (void *)InitFacingEffect, 0, (void *)func_001CE9B8, 0, (void *)OnRipRemoveNop, 0, (void *)MoveFacingEffect, 0, (void *)UpdateRip, 0, (void *)DrawFacingEffect, 0, (void *)EndEffect, 0, (void *)HandleEffectContact, 0, 0};

// data-ok: retail's bytes at 0X2D7648
void *g_vtableDelayedEffect[20] = {0, 0, 0, (void *)InitDelayedEffect, 0, (void *)func_001CE9B8, 0, (void *)OnRipRemoveNop, 0, (void *)MoveDelayedEffect, 0, (void *)UpdateMatch, 0, (void *)DrawDelayedEffect, 0, (void *)EndEffect, 0, (void *)HandleEffectContact, 0, 0};

// data-ok: retail's bytes at 0X2D7698
void *g_vtableSpinningEffect[20] = {0, 0, 0, (void *)InitEffect, 0, (void *)PostShrapnelEmit, 0, (void *)OnRipRemoveNop, 0, (void *)MoveEffect, 0, (void *)UpdateRip, 0, (void *)DrawSpinningEffect, 0, (void *)EndEffect, 0, (void *)HandleSpinningEffectImpact, 0, 0};

// data-ok: retail's bytes at 0X2D76E8
void *g_vtableHitMarkEffect[20] = {0, 0, 0, (void *)InitEffect, 0, (void *)func_001CE9B8, 0, (void *)OnRipRemoveNop, 0, (void *)MoveEffect, 0, (void *)UpdateStuck__FP5STUCKf, 0, (void *)DrawHitMarkEffect, 0, (void *)EndEffect, 0, (void *)HandleEffectContact, 0, 0};

// data-ok: retail's bytes at 0X2D7738
void *g_vtableProjectileEffect[20] = {0, 0, 0, (void *)InitEffect, 0, (void *)CopyEffectSourceIds, 0, (void *)OnRipRemoveNop, 0, (void *)MoveEffect, 0, (void *)UpdateRip, 0, (void *)DrawProjectileEffect, 0, (void *)EndEffect, 0, (void *)HandleEffectImpact, 0, 0};

// data-ok: retail's bytes at 0X2D7788
void *D_002D7788[20] = {0, 0, 0, (void *)InitEffect, 0, (void *)func_001CE9B8, 0, (void *)OnRipRemoveNop, 0, (void *)MoveEffect, 0, (void *)UpdateRip, 0, (void *)DrawEffect, 0, (void *)EndEffect, 0, (void *)HandleEffectContact, 0, 0};
