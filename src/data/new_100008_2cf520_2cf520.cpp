// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2CF520-0X2D002C (piece data/new_100008_2cf520), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern "C" void ALO_SetCloneId();
extern "C" void AddLo();
extern "C" void AddLoHierarchy();
extern "C" void AddSoLoHierarchy();
extern "C" void AddSoWaterAcceleration();
extern "C" void AddStepCustomXps();
extern "C" void AddStepguardHierarchy();
extern "C" void AdjustSoXpVelocity();
extern "C" void AdjustStepNewXp();
extern "C" void AdjustStepXpVelocity();
extern "C" void AdjustStepXps();
extern "C" void CLo_Clone();
extern "C" void CReturnZeroLo();
extern "C" void CgeomExtraStep();
extern "C" void ClearLoGrfField();
extern "C" void CloneAloHierarchy();
extern "C" void CloneGuard();
extern "C" void CloneLoVirtual();
extern "C" void ExecuteGuardScriptCmd();
extern "C" void ExitGuardScriptBeh();
extern "C" void FAbsorbGuardWkr();
extern "C" void FIsGuardInvulnerable();
extern "C" void FIsGuardWkrLethal();
extern "C" void FIsSoLocked();
extern "C" void FPointInAloParts();
extern "C" void FReturnFalseLo();
extern "C" void GetSoAngularVelocityVec();
extern "C" void GetSoCpdefi__FP2SOfP6CPDEFI();
extern "C" void GetSoVelocityVec();
extern "C" void GoalGoto_Activate();
extern "C" void GoalGoto_Deactivate();
extern "C" void GoalGoto_Init();
extern "C" void GoalGoto_Update();
extern "C" void Goal_FHandleMessage();
extern "C" void Goal_FillVjoy();
extern "C" void GrfGuardCustomXps();
extern "C" void HandleLoMessage();
extern "C" void HandleLoSpliceEvent();
extern "C" void HandleStepguardMessage();
extern "C" void InitGuardScriptBeh();
extern "C" void InitScript();
extern "C" void LO_PmatWorld();
extern "C" void LO_SetCloneId();
extern "C" void LoadLoFromBrx();
extern "C" void LoadStepFromBrx();
extern "C" void NGuardAlertLevel();
extern "C" void OnGuardAdd();
extern "C" void OnGuardRemove();
extern "C" void OnLoAdd__FP2LO();
extern "C" void OnPoActive();
extern "C" void PmatWorldSo();
extern "C" void PostGuardLoad();
extern "C" void PostLoMessage();
extern "C" void PostLoadScript();
extern "C" void PostScriptMessage();
extern "C" void PoxaAllocSo();
extern "C" void PresetStepAccel();
extern "C" void ProjectSoTransform();
extern "C" void PvtGetCidB9();
extern "C" void PvtGetCidBA();
extern "C" void PvtGetCidBB();
extern "C" void PvtGetCidBC();
extern "C" void PvtGetCidBD();
extern "C" void PvtGetCidBE();
extern "C" void PvtGetCidBF();
extern "C" void PvtGetCidC0();
extern "C" void PxfFromAloRef();
extern "C" void ReleaseAloSmKinds();
extern "C" void RemoveAloHierarchy();
extern "C" void RemoveLo();
extern "C" void RemoveLoHierarchy();
extern "C" void RemoveStepguardHierarchy();
extern "C" void RenderStepguardSelf();
extern "C" void RetainAloSmKinds();
extern "C" void RotateStepToMat();
extern "C" void SetLoGrfField();
extern "C" void SetLoParent();
extern "C" void SetLoPosMatFromLo();
extern "C" void SetLoPosMatFromXf();
extern "C" void SetPoPlayable();
extern "C" void SetSoAngularVelocityVec();
extern "C" void SetSoParent();
extern "C" void SetSoVelocityVec();
extern "C" void TranslateStepToPos();
extern "C" void UpdateAloXfWorldHierarchy();
extern "C" void UpdateGuard();
extern "C" void UpdateGuardScriptBeh();
extern "C" void UpdateLo();
extern "C" void UpdateSearchBeh();
extern "C" void UpdateSoBounds();
extern "C" void UpdateSoRoot();
extern "C" void bevy_physics_driver_1f9e70();
extern "C" void bevy_world_loads_b5_apply_xform();
extern "C" void func_00113DA0();
extern "C" void func_00114120();
extern "C" void func_00114180();
extern "C" void func_001144A0();
extern "C" void func_001144C0();
extern "C" void func_00132B08();
extern "C" void func_0016F148();
extern "C" void func_00171F58();
extern "C" void func_00171FA0();
extern "C" void func_00171FD0();
extern "C" void func_00173158();
extern "C" void func_001731B8();
extern "C" void PostGuardSpawnerLoad();
extern "C" void UpdateGuardSpawner();
extern "C" void func_001746B8();
extern "C" void func_0017CE68();
extern "C" void func_0017CEA0();
extern "C" void func_0017CED0();
extern "C" void func_0017CF10();
extern "C" void func_0017D1C0();
extern "C" void func_0017D1F0();
extern "C" void func_0017D280();
extern "C" void func_0017D2B0();
extern "C" void func_0017D2E0();
extern "C" void func_0017D330();
extern "C" void func_0017DD70();
extern "C" void func_0017DDA8();
extern "C" void func_0017DDE8();
extern "C" void func_0017DE50();
extern "C" void func_0017E3A0();
extern "C" void func_0017E3D8();
extern "C" void func_0017E410();
extern "C" void func_0017E458();
extern "C" void func_0017E888();
extern "C" void func_0017E8B8();
extern "C" void func_0017E8E8();
extern "C" void func_0017E918();
extern "C" void func_0017EB48();
extern "C" void func_0017EB88();
extern "C" void func_0017EC80();
extern "C" void func_0017ECB0();
extern "C" void func_001A5B80();
extern "C" void func_001A5E80();
extern "C" void func_001A5ED8();
extern "C" void func_001A5EE0();
extern "C" void func_001A6110();
extern "C" void func_001A6118();
extern "C" void func_001A6120();
extern "C" void func_001A6130();
extern "C" void func_001A6138();
extern "C" void func_001A6148();
extern "C" void AddLoGrfEntry();
extern "C" void func_001A6B30();
extern "C" void func_001A6C48();
extern "C" void func_001A6DC0();
extern "C" void func_001A6DC8();
extern "C" void func_001A6E80();
extern "C" void func_001A6EF0();
extern "C" void func_001A6EF8();
extern "C" void func_001C41B8();
extern "C" void func_001C4228();
extern "C" void func_001CB4E0();
extern "C" void func_001CB5C8();
extern "C" void Goal_Activate();
extern "C" void Goal_Update();
extern "C" void func_001EEFA0();
extern "C" void func_001EEFB8();
extern "C" void func_001F1F38();
extern "C" void func_001F2FE0();
extern "C" void func_001F3078();
extern "C" void func_001F3118();
extern "C" void func_001F3590();
extern "C" void func_001F3B28();
extern "C" void func_001F3CC8();
extern "C" void func_001F3FB0();
extern "C" void func_001F4010();
extern "C" void func_001F4A80();
extern "C" void func_001F4CA0();
extern "C" void func_001F4FB8();
extern "C" void func_001F7410();
extern "C" void func_001FA328();
extern "C" void func_001FA528();
extern "C" void func_001FADD0();
extern "C" void func_00204C60();
extern "C" void func_00205008();
extern "C" void func_002052E0();
extern "C" void func_00206380();
extern "C" void func_002064D8();
extern "C" void func_002082D0();
extern "C" void func_00208BE0();
extern "C" void func_00209C88();
extern "C" void func_00210330();
extern "C" void func_002297F0();
extern "C" void func_0022FBD8();

// data-ok: retail's bytes at 0X2CF520
void *D_002CF520[182] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleStepguardMessage, 0, (void *)func_00113DA0, 0, (void *)func_0016F148, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)func_002064D8, 0, (void *)UpdateSoRoot, 0, (void *)LoadStepFromBrx, 0, (void *)PostGuardLoad, 0, (void *)UpdateGuard, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderStepguardSelf, 0, (void *)func_001F3CC8, 0, (void *)func_001F3B28, 0, (void *)RemoveStepguardHierarchy, 0, (void *)AddStepguardHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)OnGuardAdd, 0, (void *)OnGuardRemove, 0, (void *)CReturnZeroLo, 0, (void *)TranslateStepToPos, 0, (void *)RotateStepToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)func_001F4010, 0, (void *)func_002052E0, 0, (void *)func_001F4A80, 0, (void *)CloneAloHierarchy, 0, (void *)CloneGuard, 0, (void *)func_001F3118, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)func_001A6DC8, 0, (void *)func_001F2FE0, 0, (void *)func_001F3078, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi__FP2SOfP6CPDEFI, 0, (void *)PxfFromAloRef, 0, (void *)func_001F4CA0, 0, (void *)PoxaAllocSo, 0, (void *)func_00204C60, 0, (void *)AdjustStepNewXp, 0, (void *)func_001F4FB8, 0, (void *)AdjustStepXpVelocity, 0, (void *)AdjustStepXps, 0, (void *)func_00209C88, 0, (void *)AddStepCustomXps, 0, (void *)func_00206380, 0, (void *)FIsSoLocked, 0, (void *)CgeomExtraStep, 0, (void *)func_001F3590, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)func_001FA328, 0, (void *)func_001FA528, 0, (void *)AdjustSoXpVelocity, 0, (void *)func_001FADD0, 0, (void *)PresetStepAccel, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)func_001F7410, 0, (void *)FAbsorbGuardWkr, 0, (void *)FIsGuardInvulnerable, 0, (void *)NGuardAlertLevel, 0, (void *)OnPoActive, 0, (void *)SetPoPlayable, 0, (void *)func_001C41B8, 0, (void *)func_001C4228, 0, (void *)func_00205008, 0, (void *)RetainAloSmKinds, 0, (void *)ReleaseAloSmKinds, 0, (void *)GrfGuardCustomXps, 0, (void *)FIsGuardWkrLethal, 0, (void *)func_001F1F38, 0, (void *)func_002082D0, 0, (void *)func_00208BE0, 0, 0};

// data-ok: retail's bytes at 0X2CF7F8
void *D_002CF7F8[34] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)func_001144A0, 0, (void *)InitGuardScriptBeh, 0, (void *)Goal_Activate, 0, (void *)ExitGuardScriptBeh, 0, (void *)UpdateGuardScriptBeh, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, (void *)ExecuteGuardScriptCmd, 0, 0};

// data-ok: retail's bytes at 0X2CF880
void *D_002CF880[100] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)func_00114120, 0, (void *)InitScript, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetLoParent, 0, (void *)AddLoHierarchy, 0, (void *)RemoveLoHierarchy, 0, (void *)func_001A5B80, 0, (void *)LoadLoFromBrx, 0, (void *)PostLoadScript, 0, (void *)UpdateLo, 0, (void *)func_001A5E80, 0, (void *)func_0022FBD8, 0, (void *)func_001A5ED8, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)RemoveAloHierarchy, 0, (void *)AddLoGrfEntry, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)func_001CB4E0, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)func_001A6110, 0, (void *)func_001A6118, 0, (void *)LO_PmatWorld, 0, (void *)func_001A6B30, 0, (void *)func_001A6120, 0, (void *)func_001A6138, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)bevy_world_loads_b5_apply_xform, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)CLo_Clone, 0, (void *)func_001A6C48, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)func_001A6DC0, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, 0};

// data-ok: retail's bytes at 0X2CFA10
void *D_002CFA10[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)func_001144C0, 0, (void *)func_00171F58, 0, (void *)func_00171FA0, 0, (void *)func_00171FD0, 0, (void *)UpdateSearchBeh, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2CFA90
void *D_002CFA90[100] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)func_00114180, 0, (void *)func_00173158, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetLoParent, 0, (void *)AddLoHierarchy, 0, (void *)func_001746B8, 0, (void *)func_001A5B80, 0, (void *)func_001731B8, 0, (void *)PostGuardSpawnerLoad, 0, (void *)UpdateGuardSpawner, 0, (void *)func_001A5E80, 0, (void *)func_0022FBD8, 0, (void *)func_001A5ED8, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)RemoveAloHierarchy, 0, (void *)AddLoGrfEntry, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)func_001CB4E0, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)func_001A6110, 0, (void *)func_001A6118, 0, (void *)LO_PmatWorld, 0, (void *)func_001A6B30, 0, (void *)func_001A6120, 0, (void *)func_001A6138, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)bevy_world_loads_b5_apply_xform, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)CLo_Clone, 0, (void *)func_001A6C48, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)func_001A6DC0, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, 0};

// data-ok: retail's bytes at 0X2CFC20
void *D_002CFC20[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidBF, 0, (void *)func_0017E888, 0, (void *)func_0017E8B8, 0, (void *)func_0017E8E8, 0, (void *)func_0017E918, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2CFCA0
void *D_002CFCA0[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidBE, 0, (void *)func_0017E3A0, 0, (void *)func_0017E3D8, 0, (void *)func_0017E410, 0, (void *)func_0017E458, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2CFD20
void *D_002CFD20[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidBD, 0, (void *)func_0017DD70, 0, (void *)func_0017DDA8, 0, (void *)func_0017DDE8, 0, (void *)func_0017DE50, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2CFDA0
void *D_002CFDA0[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidC0, 0, (void *)func_0017EB48, 0, (void *)func_0017EB88, 0, (void *)func_0017EC80, 0, (void *)func_0017ECB0, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2CFE20
void *D_002CFE20[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidBA, 0, (void *)GoalGoto_Init, 0, (void *)GoalGoto_Activate, 0, (void *)GoalGoto_Deactivate, 0, (void *)GoalGoto_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2CFEA0
void *D_002CFEA0[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidBC, 0, (void *)func_0017D2B0, 0, (void *)func_0017D2E0, 0, (void *)func_0017D330, 0, (void *)Goal_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2CFF20
void *D_002CFF20[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidBB, 0, (void *)func_0017D1C0, 0, (void *)func_0017D1F0, 0, (void *)func_0017D280, 0, (void *)Goal_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2CFFA0
void *D_002CFFA0[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidB9, 0, (void *)func_0017CE68, 0, (void *)func_0017CEA0, 0, (void *)func_0017CED0, 0, (void *)func_0017CF10, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2D0020
unsigned int D_002D0020[3] = {0, 0, 0};
