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
extern "C" void PostLeafEmit__FP4LEAFP5EMITB();
extern "C" void ResolveEffectTarget();
extern "C" void PostShrapnelEmit__FP8SHRAPNELP5EMITB();
extern "C" void MoveDriftingEffect();
extern "C" void MoveFacingEffect();
extern "C" void MoveTumblingEffect();
extern "C" void MoveDelayedEffect();
extern "C" void MoveEffect();
extern "C" void ProjectSmackTransform__FP5SMACKf();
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
extern "C" void UpdateMatch__FP5MATCHf();
extern "C" void SendEffectMessagesAtRate();
extern "C" void UpdateRip__FP3RIPf();
extern "C" void RunEffectEndCallback();
extern "C" void UpdateStuck__FP5STUCKf();
extern "C" void func_001CE9B8();

// data-ok: retail's bytes at 0X2D7468
void *D_002D7468[20] = {0, 0, 0, (void *)InitEffect, 0, (void *)ResolveEffectTarget, 0, (void *)OnRipRemoveNop, 0, (void *)MoveEffect, 0, (void *)SendEffectMessagesAtRate, 0, (void *)DrawEffect, 0, (void *)EndEffect, 0, (void *)HandleEffectContact, 0, 0};

// data-ok: retail's bytes at 0X2D74B8
void *D_002D74B8[20] = {0, 0, 0, (void *)InitEffect, 0, (void *)PostLeafEmit__FP4LEAFP5EMITB, 0, (void *)OnRipRemoveNop, 0, (void *)MoveTumblingEffect, 0, (void *)UpdateRip__FP3RIPf, 0, (void *)DrawEffect, 0, (void *)EndEffect, 0, (void *)HandleTumblingEffectImpact, 0, 0};

// data-ok: retail's bytes at 0X2D7508
void *D_002D7508[20] = {0, 0, 0, (void *)InitRisingEffect, 0, (void *)func_001CE9B8, 0, (void *)OnRipRemoveNop, 0, (void *)MoveDriftingEffect, 0, (void *)UpdateRip__FP3RIPf, 0, (void *)DrawEffect, 0, (void *)EndEffectWithImpactOnExit, 0, (void *)HandleEffectContact, 0, 0};

// data-ok: retail's bytes at 0X2D7558
void *D_002D7558[20] = {0, 0, 0, (void *)InitFallingEffect, 0, (void *)CopyFallingEffectImpactShape, 0, (void *)OnRipRemoveNop, 0, (void *)MoveEffect, 0, (void *)UpdateRip__FP3RIPf, 0, (void *)DrawEffect, 0, (void *)EndEffectWithImpact, 0, (void *)HandleEffectContact, 0, 0};

// data-ok: retail's bytes at 0X2D75A8
void *D_002D75A8[20] = {0, 0, 0, (void *)InitCameraSpaceEffect, 0, (void *)func_001CE9B8, 0, (void *)OnRipRemoveNop, 0, (void *)ProjectSmackTransform__FP5SMACKf, 0, (void *)RunEffectEndCallback, 0, (void *)DrawCameraSpaceEffect, 0, (void *)EndEffect, 0, (void *)HandleEffectContact, 0, 0};

// data-ok: retail's bytes at 0X2D75F8
void *D_002D75F8[20] = {0, 0, 0, (void *)InitFacingEffect, 0, (void *)func_001CE9B8, 0, (void *)OnRipRemoveNop, 0, (void *)MoveFacingEffect, 0, (void *)UpdateRip__FP3RIPf, 0, (void *)DrawFacingEffect, 0, (void *)EndEffect, 0, (void *)HandleEffectContact, 0, 0};

// data-ok: retail's bytes at 0X2D7648
void *D_002D7648[20] = {0, 0, 0, (void *)InitDelayedEffect, 0, (void *)func_001CE9B8, 0, (void *)OnRipRemoveNop, 0, (void *)MoveDelayedEffect, 0, (void *)UpdateMatch__FP5MATCHf, 0, (void *)DrawDelayedEffect, 0, (void *)EndEffect, 0, (void *)HandleEffectContact, 0, 0};

// data-ok: retail's bytes at 0X2D7698
void *D_002D7698[20] = {0, 0, 0, (void *)InitEffect, 0, (void *)PostShrapnelEmit__FP8SHRAPNELP5EMITB, 0, (void *)OnRipRemoveNop, 0, (void *)MoveEffect, 0, (void *)UpdateRip__FP3RIPf, 0, (void *)DrawSpinningEffect, 0, (void *)EndEffect, 0, (void *)HandleSpinningEffectImpact, 0, 0};

// data-ok: retail's bytes at 0X2D76E8
void *D_002D76E8[20] = {0, 0, 0, (void *)InitEffect, 0, (void *)func_001CE9B8, 0, (void *)OnRipRemoveNop, 0, (void *)MoveEffect, 0, (void *)UpdateStuck__FP5STUCKf, 0, (void *)DrawHitMarkEffect, 0, (void *)EndEffect, 0, (void *)HandleEffectContact, 0, 0};

// data-ok: retail's bytes at 0X2D7738
void *D_002D7738[20] = {0, 0, 0, (void *)InitEffect, 0, (void *)CopyEffectSourceIds, 0, (void *)OnRipRemoveNop, 0, (void *)MoveEffect, 0, (void *)UpdateRip__FP3RIPf, 0, (void *)DrawProjectileEffect, 0, (void *)EndEffect, 0, (void *)HandleEffectImpact, 0, 0};

// data-ok: retail's bytes at 0X2D7788
void *D_002D7788[20] = {0, 0, 0, (void *)InitEffect, 0, (void *)func_001CE9B8, 0, (void *)OnRipRemoveNop, 0, (void *)MoveEffect, 0, (void *)UpdateRip__FP3RIPf, 0, (void *)DrawEffect, 0, (void *)EndEffect, 0, (void *)HandleEffectContact, 0, 0};
