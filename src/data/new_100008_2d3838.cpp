// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2D3838-0X2D4220 (piece data/new_100008_2d3838), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern "C" void ALO_SetCloneId();
extern "C" void AccelSlotSoRotation();
extern "C" void AddBombCustomXps();
extern "C" void AddLo();
extern "C" void AddSoGravityAcceleration();
extern "C" void AddSoLoHierarchy();
extern "C" void AddSoWaterAcceleration();
extern "C" void AdjustSoXpVelocity();
extern "C" void Bomb_OnPoolClaim();
extern "C" void CBomb_PostLoad();
extern "C" void CReturnZeroLo();
extern "C" void CSo_Clone();
extern "C" void CloneAloHierarchy();
extern "C" void FAbsorbBombWkr();
extern "C" void FAbsorbSlotSoWkr();
extern "C" void FIgnoreSoIntersection();
extern "C" void FIsSoLocked();
extern "C" void FPointInAloParts();
extern "C" void FReturnFalseLo();
extern "C" void FireMissile();
extern "C" void FireSplmiss__FP7SPLMISSP3ALOP6VECTOR();
extern "C" void GetSoAngularVelocityVec();
extern "C" void GetSoCpdefi__FP2SOfP6CPDEFI();
extern "C" void GetSoVelocityVec();
extern "C" void HandleBombMessage__FP4BOMB5MSGIDPv();
extern "C" void HandleLoSpliceEvent();
extern "C" void HandleSlotSoMessage();
extern "C" void InitMissile();
extern "C" void InitRov__FP3ROV();
extern "C" void InitTarmiss();
extern "C" void LoadBombFromBrx();
extern "C" void MatchSoOtherObject();
extern "C" void OnLoAdd__FP2LO();
extern "C" void PmatWorldSo();
extern "C" void PostLoMessage();
extern "C" void PoxaAllocSo();
extern "C" void PresetGroundmissAccel();
extern "C" void PresetTarmissAccel();
extern "C" void ProjectSlotSoTransform();
extern "C" void ProjectSoTransform();
extern "C" void PxfFromAloRef();
extern "C" void RemoveLo();
extern "C" void RenderSoSelf_thunk();
extern "C" void RotateSoToMat();
extern "C" void SetSoAngularVelocityVec();
extern "C" void SetSoParent();
extern "C" void SetSoVelocityVec();
extern "C" void StickTrigBomb();
extern "C" void TranslateSoToPos();
extern "C" void UpdateAloXfWorldHierarchy();
extern "C" void UpdateBomb__FP4BOMBf();
extern "C" void UpdateSlotSo();
extern "C" void UpdateSoBounds();
extern "C" void UpdateSoRoot();
extern "C" void bevy_physics_driver_1f9e70();
extern "C" void PclassinfoMissile();
extern "C" void PclassinfoRov();
extern "C" void PclassinfoTarmiss();
extern "C" void PclassinfoSlotSo();
extern "C" void func_00132B08();
extern "C" void func_0013AEB0();
extern "C" void SetAloGrfzon();
extern "C" void func_001A6EF0();
extern "C" void func_001A6EF8();
extern "C" void InitSlotSo();
extern "C" void ResetSlotSo();
extern "C" void LoadSlotSoFromBrx();
extern "C" void PostLoadSlotSo();
extern "C" void OnAddSlotSo();
extern "C" void LoadMissileFromBrx();
extern "C" void ResetMissile();
extern "C" void NTrigBombIgnoreIntersection();
extern "C" void SO_OnPoolRelease();
extern "C" void SetSoGrfField();
extern "C" void ClearSoGrfField();
extern "C" void SetSoRadius();
extern "C" void InitSoPhysDefaults();
extern "C" void SetSoRender();
extern "C" void RenderSoSelf();
extern "C" void RenderSoAll();
extern "C" void RemoveSoHierarchy();
extern "C" void AddSoHierarchy();
extern "C" void func_001F3FB0();
extern "C" void TransformSoByMatrix();
extern "C" void MatchSoXfMotion();
extern "C" void RemapSoXfRef();
extern "C" void QueueSoContactCallback();
extern "C" void func_001F4FA8();
extern "C" void AdjustSoNewXp();
extern "C" void func_001F4FB8();
extern "C" void func_001F4FC0();
extern "C" void func_001F5988();
extern "C" void func_001F5990();
extern "C" void func_001F5998();
extern "C" void AbsorbSoContactWkrs();
extern "C" void ApplySoPendingVelocity();
extern "C" void ApplySoPendingDisplacement();
extern "C" void GetSoVelocityAtPos();
extern "C" void func_00210330();
extern "C" void func_002297F0();

// data-ok: retail's bytes at 0X2D3838
void *D_002D3838[154] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleSlotSoMessage, 0, (void *)PclassinfoSlotSo, 0, (void *)InitSlotSo, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)ResetSlotSo, 0, (void *)UpdateSoRoot, 0, (void *)LoadSlotSoFromBrx, 0, (void *)PostLoadSlotSo, 0, (void *)UpdateSlotSo, 0, (void *)ProjectSlotSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderSoSelf_thunk, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveSoHierarchy, 0, (void *)AddSoHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)OnAddSlotSo, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)CSo_Clone, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi__FP2SOfP6CPDEFI, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)AdjustSoNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)QueueSoContactCallback, 0, (void *)func_001F4FA8, 0, (void *)func_001F5990, 0, (void *)FIgnoreSoIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)AccelSlotSoRotation, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbSlotSoWkr, 0, 0};

// data-ok: retail's bytes at 0X2D3AA0
void *D_002D3AA0[160] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleBombMessage__FP4BOMB5MSGIDPv, 0, (void *)PclassinfoTarmiss, 0, (void *)InitTarmiss, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)ResetMissile, 0, (void *)UpdateSoRoot, 0, (void *)LoadMissileFromBrx, 0, (void *)CBomb_PostLoad, 0, (void *)UpdateBomb__FP4BOMBf, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderSoSelf, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveSoHierarchy, 0, (void *)AddSoHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)Bomb_OnPoolClaim, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)CSo_Clone, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi__FP2SOfP6CPDEFI, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)AdjustSoNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)func_0013AEB0, 0, (void *)func_001F4FA8, 0, (void *)AddBombCustomXps, 0, (void *)NTrigBombIgnoreIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)PresetTarmissAccel, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbBombWkr, 0, (void *)LoadBombFromBrx, 0, (void *)StickTrigBomb, 0, (void *)FireSplmiss__FP7SPLMISSP3ALOP6VECTOR, 0, 0};

// data-ok: retail's bytes at 0X2D3D20
void *D_002D3D20[160] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleBombMessage__FP4BOMB5MSGIDPv, 0, (void *)PclassinfoRov, 0, (void *)InitRov__FP3ROV, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)ResetMissile, 0, (void *)UpdateSoRoot, 0, (void *)LoadMissileFromBrx, 0, (void *)CBomb_PostLoad, 0, (void *)UpdateBomb__FP4BOMBf, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderSoSelf, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveSoHierarchy, 0, (void *)AddSoHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)Bomb_OnPoolClaim, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)CSo_Clone, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi__FP2SOfP6CPDEFI, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)AdjustSoNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)func_0013AEB0, 0, (void *)func_001F4FA8, 0, (void *)AddBombCustomXps, 0, (void *)NTrigBombIgnoreIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)PresetGroundmissAccel, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbBombWkr, 0, (void *)LoadBombFromBrx, 0, (void *)StickTrigBomb, 0, (void *)FireMissile, 0, 0};

// data-ok: retail's bytes at 0X2D3FA0
void *D_002D3FA0[160] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleBombMessage__FP4BOMB5MSGIDPv, 0, (void *)PclassinfoMissile, 0, (void *)InitMissile, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)ResetMissile, 0, (void *)UpdateSoRoot, 0, (void *)LoadMissileFromBrx, 0, (void *)CBomb_PostLoad, 0, (void *)UpdateBomb__FP4BOMBf, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderSoSelf, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveSoHierarchy, 0, (void *)AddSoHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)Bomb_OnPoolClaim, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)CSo_Clone, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi__FP2SOfP6CPDEFI, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)AdjustSoNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)func_0013AEB0, 0, (void *)func_001F4FA8, 0, (void *)AddBombCustomXps, 0, (void *)NTrigBombIgnoreIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)AddSoGravityAcceleration, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbBombWkr, 0, (void *)LoadBombFromBrx, 0, (void *)StickTrigBomb, 0, (void *)FireMissile, 0, 0};
