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
struct CPDEFI;
struct SO;
void GetSoCpdefi(SO *pso, float dt, CPDEFI *pcpdefi);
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
extern "C" void PclassinfoScript();
extern "C" void PclassinfoGuardSpawner();
extern "C" void PclassinfoGoalScript();
extern "C" void PclassinfoGoalSearch();
extern "C" void func_00132B08();
extern "C" void func_0016F148();
extern "C" void InitSearchBeh();
extern "C" void EnterSearchBeh();
extern "C" void ExitSearchBeh();
extern "C" void InitGuardSpawner();
extern "C" void LoadGuardSpawnerFromBrx();
extern "C" void PostGuardSpawnerLoad();
extern "C" void UpdateGuardSpawner();
extern "C" void RemoveGuardSpawner();
extern "C" void GoalB9_Init();
extern "C" void GoalB9_Activate();
extern "C" void GoalB9_Deactivate();
extern "C" void GoalB9_Update();
extern "C" void GoalBB_Init();
extern "C" void GoalBB_Activate();
extern "C" void GoalBB_Deactivate();
extern "C" void GoalBC_Init();
extern "C" void GoalBC_Activate();
extern "C" void GoalBC_Deactivate();
extern "C" void GoalFlee_Init();
extern "C" void GoalFlee_Activate();
extern "C" void GoalFlee_Deactivate();
extern "C" void GoalFlee_Update();
extern "C" void GoalFollowRoute_Init();
extern "C" void GoalFollowRoute_Activate();
extern "C" void GoalFollowRoute_Deactivate();
extern "C" void GoalFollowRoute_Update();
extern "C" void GoalSnapToPoint_Init();
extern "C" void GoalSnapToPoint_Activate();
extern "C" void GoalSnapToPoint_Deactivate();
extern "C" void GoalSnapToPoint_Update();
extern "C" void GoalFollowCurve_Init();
extern "C" void GoalFollowCurve_Activate();
extern "C" void GoalFollowCurve_Deactivate();
extern "C" void GoalFollowCurve_Update();
extern "C" void UpdateLoRoot();
extern "C" void func_001A5E80();
extern "C" void func_001A5ED8();
extern "C" void func_001A5EE0();
extern "C" void func_001A6110();
extern "C" void func_001A6118();
extern "C" void VecLoVelocity();
extern "C" void func_001A6130();
extern "C" void VecLoAngularVelocity();
extern "C" void func_001A6148();
extern "C" void AddLoGrfEntry();
extern "C" void PxfLoIdentity();
extern "C" void SetLoRadius();
extern "C" void LO_SetGrfzon();
extern "C" void SetAloGrfzon();
extern "C" void func_001A6E80();
extern "C" void func_001A6EF0();
extern "C" void func_001A6EF8();
extern "C" void FIsPoAvailable();
extern "C" void SendPoHealthPowerMessage();
extern "C" void SetLoGrfzonFromLo();
extern "C" void func_001CB5C8();
extern "C" void Goal_Activate();
extern "C" void Goal_Update();
extern "C" void func_001EEFA0();
extern "C" void func_001EEFB8();
extern "C" void SetGuardHide();
extern "C" void SetSoGrfField();
extern "C" void ClearSoGrfField();
extern "C" void SetSoRadius();
extern "C" void InitSoPhysDefaults();
extern "C" void SetSoRender();
extern "C" void RenderSoAll();
extern "C" void func_001F3FB0();
extern "C" void TransformSoByMatrix();
extern "C" void MatchSoXfMotion();
extern "C" void RemapSoXfRef();
extern "C" void func_001F4FB8();
extern "C" void AbsorbSoContactWkrs();
extern "C" void ApplySoPendingVelocity();
extern "C" void ApplySoPendingDisplacement();
extern "C" void GetSoVelocityAtPos();
extern "C" void RemoveStepBaseXp();
extern "C" void AddStepAxisXps();
extern "C" void MatchStepOtherObject();
extern "C" void NGuardIgnoreIntersection();
extern "C" void RemoveStepguardLoHierarchy();
extern "C" void PloPickGuardTarget();
extern "C" void FCanGuardSenseStimulus();
extern "C" void AddGuardPathAxisXps();
extern "C" void func_00210330();
extern "C" void func_002297F0();
extern "C" void func_0022FBD8();

// data-ok: retail's bytes at 0X2CF520
void *D_002CF520[182] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleStepguardMessage, 0, (void *)func_00113DA0, 0, (void *)func_0016F148, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)RemoveStepguardLoHierarchy, 0, (void *)UpdateSoRoot, 0, (void *)LoadStepFromBrx, 0, (void *)PostGuardLoad, 0, (void *)UpdateGuard, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderStepguardSelf, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveStepguardHierarchy, 0, (void *)AddStepguardHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)OnGuardAdd, 0, (void *)OnGuardRemove, 0, (void *)CReturnZeroLo, 0, (void *)TranslateStepToPos, 0, (void *)RotateStepToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchStepOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)CloneGuard, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)RemoveStepBaseXp, 0, (void *)AdjustStepNewXp, 0, (void *)func_001F4FB8, 0, (void *)AdjustStepXpVelocity, 0, (void *)AdjustStepXps, 0, (void *)AddGuardPathAxisXps, 0, (void *)AddStepCustomXps, 0, (void *)NGuardIgnoreIntersection, 0, (void *)FIsSoLocked, 0, (void *)CgeomExtraStep, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)PresetStepAccel, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbGuardWkr, 0, (void *)FIsGuardInvulnerable, 0, (void *)NGuardAlertLevel, 0, (void *)OnPoActive, 0, (void *)SetPoPlayable, 0, (void *)FIsPoAvailable, 0, (void *)SendPoHealthPowerMessage, 0, (void *)AddStepAxisXps, 0, (void *)RetainAloSmKinds, 0, (void *)ReleaseAloSmKinds, 0, (void *)GrfGuardCustomXps, 0, (void *)FIsGuardWkrLethal, 0, (void *)SetGuardHide, 0, (void *)PloPickGuardTarget, 0, (void *)FCanGuardSenseStimulus, 0, 0};

// data-ok: retail's bytes at 0X2CF7F8
void *g_vtableGuardScriptBeh[34] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoGoalScript, 0, (void *)InitGuardScriptBeh, 0, (void *)Goal_Activate, 0, (void *)ExitGuardScriptBeh, 0, (void *)UpdateGuardScriptBeh, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, (void *)ExecuteGuardScriptCmd, 0, 0};

// data-ok: retail's bytes at 0X2CF880
void *g_vtableScript[100] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoScript, 0, (void *)InitScript, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetLoParent, 0, (void *)AddLoHierarchy, 0, (void *)RemoveLoHierarchy, 0, (void *)UpdateLoRoot, 0, (void *)LoadLoFromBrx, 0, (void *)PostLoadScript, 0, (void *)UpdateLo, 0, (void *)func_001A5E80, 0, (void *)func_0022FBD8, 0, (void *)func_001A5ED8, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)RemoveAloHierarchy, 0, (void *)AddLoGrfEntry, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)func_001A6110, 0, (void *)func_001A6118, 0, (void *)LO_PmatWorld, 0, (void *)PxfLoIdentity, 0, (void *)VecLoVelocity, 0, (void *)VecLoAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)bevy_world_loads_b5_apply_xform, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)CLo_Clone, 0, (void *)SetLoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, 0};

// data-ok: retail's bytes at 0X2CFA10
void *g_vtableSearchBeh[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoGoalSearch, 0, (void *)InitSearchBeh, 0, (void *)EnterSearchBeh, 0, (void *)ExitSearchBeh, 0, (void *)UpdateSearchBeh, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2CFA90
void *g_vtableGuardSpawner[100] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoGuardSpawner, 0, (void *)InitGuardSpawner, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetLoParent, 0, (void *)AddLoHierarchy, 0, (void *)RemoveGuardSpawner, 0, (void *)UpdateLoRoot, 0, (void *)LoadGuardSpawnerFromBrx, 0, (void *)PostGuardSpawnerLoad, 0, (void *)UpdateGuardSpawner, 0, (void *)func_001A5E80, 0, (void *)func_0022FBD8, 0, (void *)func_001A5ED8, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)RemoveAloHierarchy, 0, (void *)AddLoGrfEntry, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)func_001A6110, 0, (void *)func_001A6118, 0, (void *)LO_PmatWorld, 0, (void *)PxfLoIdentity, 0, (void *)VecLoVelocity, 0, (void *)VecLoAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)bevy_world_loads_b5_apply_xform, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)CLo_Clone, 0, (void *)SetLoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, 0};

// data-ok: retail's bytes at 0X2CFC20
void *g_vtableGoalSnapToPoint[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidBF, 0, (void *)GoalSnapToPoint_Init, 0, (void *)GoalSnapToPoint_Activate, 0, (void *)GoalSnapToPoint_Deactivate, 0, (void *)GoalSnapToPoint_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2CFCA0
void *D_002CFCA0[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidBE, 0, (void *)GoalFollowRoute_Init, 0, (void *)GoalFollowRoute_Activate, 0, (void *)GoalFollowRoute_Deactivate, 0, (void *)GoalFollowRoute_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2CFD20
void *g_vtableGoalFlee[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidBD, 0, (void *)GoalFlee_Init, 0, (void *)GoalFlee_Activate, 0, (void *)GoalFlee_Deactivate, 0, (void *)GoalFlee_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2CFDA0
void *D_002CFDA0[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidC0, 0, (void *)GoalFollowCurve_Init, 0, (void *)GoalFollowCurve_Activate, 0, (void *)GoalFollowCurve_Deactivate, 0, (void *)GoalFollowCurve_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2CFE20
void *g_vtableGoalGoto[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidBA, 0, (void *)GoalGoto_Init, 0, (void *)GoalGoto_Activate, 0, (void *)GoalGoto_Deactivate, 0, (void *)GoalGoto_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2CFEA0
void *D_002CFEA0[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidBC, 0, (void *)GoalBC_Init, 0, (void *)GoalBC_Activate, 0, (void *)GoalBC_Deactivate, 0, (void *)Goal_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2CFF20
void *D_002CFF20[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidBB, 0, (void *)GoalBB_Init, 0, (void *)GoalBB_Activate, 0, (void *)GoalBB_Deactivate, 0, (void *)Goal_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2CFFA0
void *D_002CFFA0[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidB9, 0, (void *)GoalB9_Init, 0, (void *)GoalB9_Activate, 0, (void *)GoalB9_Deactivate, 0, (void *)GoalB9_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2D0020
unsigned int D_002D0020[3] = {0, 0, 0};
