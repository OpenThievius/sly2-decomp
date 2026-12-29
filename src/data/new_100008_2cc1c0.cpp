// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2CC1C0-0X2CD378 (piece data/new_100008_2cc1c0), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern "C" void ALO_SetCloneId();
extern "C" void AddLo();
extern "C" void AddLoHierarchy();
extern "C" void AddSoGravityAcceleration();
extern "C" void AddSoLoHierarchy();
extern "C" void AddSoWaterAcceleration();
extern "C" void AddStepCustomXps();
extern "C" void AddStepguardHierarchy();
extern "C" void AdjustSoXpVelocity();
extern "C" void AdjustStepNewXp();
extern "C" void AdjustStepXpVelocity();
extern "C" void AdjustStepXps();
extern "C" void ApplyXfmProxy();
extern "C" void CLo_Clone();
extern "C" void CReturnZeroLo();
extern "C" void CSo_Clone();
extern "C" void CSo_LoadFromBrx();
extern "C" void CVolbtn_PostLoad();
extern "C" void CgeomExtraStep();
extern "C" void ClearLoGrfField();
extern "C" void CloneAloHierarchy();
extern "C" void CloneButton();
extern "C" void CloneGuard();
extern "C" void CloneLoVirtual();
extern "C" void CloneVolbtn__FP6VOLBTNT0();
extern "C" void FAbsorbButtonWkr();
extern "C" void FAbsorbGuardWkr();
extern "C" void FAbsorbSoWkr();
extern "C" void FIgnoreSoIntersection();
extern "C" void FIsGuardInvulnerable();
extern "C" void FIsGuardWkrLethal();
extern "C" void FIsSoLocked();
extern "C" void FPointInAloParts();
extern "C" void FReturnFalseLo();
extern "C" void FUN_0012a860();
extern "C" void GetSoAngularVelocityVec();
struct CPDEFI;
struct SO;
void GetSoCpdefi(SO *pso, float dt, CPDEFI *pcpdefi);
extern "C" void GetSoVelocityVec();
extern "C" void GetXfmAngularVelocity();
extern "C" void GetXfmMatWorld();
extern "C" void GetXfmVelocity();
extern "C" void GoalFollowCrvVjoy_Activate();
extern "C" void GoalFollowCrvVjoy_FillVjoy();
extern "C" void GoalFollowCrvVjoy_Init();
extern "C" void GoalFollowCrvVjoy_Update();
extern "C" void GoalFollowCrv_SetState();
extern "C" void GoalMurrayAi_Update();
extern "C" void Goal_Deactivate();
extern "C" void Goal_FHandleMessage();
extern "C" void Goal_FillVjoy();
extern "C" void GrfGuardCustomXps();
extern "C" void HandleLoMessage();
extern "C" void HandleLoSpliceEvent();
extern "C" void HandleStepguardMessage();
extern "C" void HandleWipeMessage();
extern "C" void InitButton();
extern "C" void InitLo();
extern "C" void InitVolbtn();
extern "C" void InitWipe();
extern "C" void LO_PmatWorld();
extern "C" void LO_SetCloneId();
extern "C" void LoadButtonFromBrx();
extern "C" void LoadStepFromBrx();
extern "C" void LoadVolbtnFromBrx__FP6VOLBTNP14BufferedStream();
extern "C" void MatchSoOtherObject();
extern "C" void NGuardAlertLevel();
extern "C" void OnGuardAdd();
extern "C" void OnGuardRemove();
extern "C" void OnLoAdd__FP2LO();
extern "C" void OnPoActive();
extern "C" void PmatWorldSo();
extern "C" void PostButtonLoad();
extern "C" void PostGuardLoad();
extern "C" void PostLoMessage();
extern "C" void PostScriptMessage();
extern "C" void PostWipeLoad();
extern "C" void PoxaAllocSo();
extern "C" void PresetStepAccel();
extern "C" void ProjectSoTransform();
extern "C" void PvtGetCidB6();
extern "C" void PvtGetCidC1();
extern "C" void PvtGetCidC2();
extern "C" void PvtGetCidC3();
extern "C" void PvtGetCidC4();
extern "C" void PvtGetCidC5();
extern "C" void PvtGetCidC6();
extern "C" void PxfFromAloRef();
extern "C" void ReleaseAloSmKinds();
extern "C" void RemoveAloHierarchy();
extern "C" void RemoveLo();
extern "C" void RemoveLoHierarchy();
extern "C" void RemoveSoLoHierarchy();
extern "C" void RemoveStepguardHierarchy();
extern "C" void RemoveVolbtn();
extern "C" void RenderStepguardSelf();
extern "C" void RetainAloSmKinds();
extern "C" void RotateSoToMat();
extern "C" void RotateStepToMat();
extern "C" void RotateXfmToMat();
extern "C" void SetLoGrfField();
extern "C" void SetLoParent();
extern "C" void SetLoPosMatFromLo();
extern "C" void SetLoPosMatFromXf();
extern "C" void SetPoPlayable();
extern "C" void SetSoAngularVelocityVec();
extern "C" void SetSoParent();
extern "C" void SetSoVelocityVec();
extern "C" void SetXfmParent();
extern "C" void TranslateSoToPos();
extern "C" void TranslateStepToPos();
extern "C" void TranslateXfmToPos();
extern "C" void UpdateAloXfWorldHierarchy();
extern "C" void UpdateButton();
extern "C" void UpdateGuard();
extern "C" void UpdateLo();
extern "C" void UpdateSoBounds();
extern "C" void UpdateSoRoot();
extern "C" void UpdateVolbtn();
extern "C" void UpdateWipeState();
extern "C" void bevy_physics_driver_1f9e70();
extern "C" void bevy_world_loads_b5_apply_xform();
extern "C" void PclassinfoVolbtn();
extern "C" void PclassinfoPatrolGuard();
extern "C" void func_00113E10();
extern "C" void PclassinfoButton();
extern "C" void PclassinfoWipe();
extern "C" void PclassinfoPath();
extern "C" void PclassinfoGoalFollowCrvVjoy();
extern "C" void func_00132B08();
extern "C" void GoalGotoPos_Init();
extern "C" void GoalGotoPos_Activate();
extern "C" void GoalPartnerFollow_Init();
extern "C" void GoalPartnerFollow_Activate();
extern "C" void GoalPartnerFollow_Deactivate();
extern "C" void GoalPartnerFollow_Update();
extern "C" void GoalPartnerAttackMurray_Init();
extern "C" void GoalPartnerAttackMurray_Activate();
extern "C" void GoalPartnerAttackMurray_Deactivate();
extern "C" void GoalPartnerAttackMurray_Update();
extern "C" void GoalPartnerAttackMurray_FillVjoy();
extern "C" void GoalPartnerAttackBentley_Init();
extern "C" void GoalPartnerAttackBentley_Activate();
extern "C" void GoalPartnerAttackBentley_Deactivate();
extern "C" void GoalPartnerAttackBentley_Update();
extern "C" void GoalPartnerAttackBentley_FillVjoy();
extern "C" void GoalPartnerAttackSly_Init();
extern "C" void GoalPartnerAttackSly_Activate();
extern "C" void GoalPartnerAttackSly_Deactivate();
extern "C" void GoalPartnerAttackSly_Update();
extern "C" void GoalPartnerAttackSly_FillVjoy();
extern "C" void GoalMurrayHold_Activate();
extern "C" void GoalMurrayHold_Deactivate();
extern "C" void RemoveButton();
extern "C" void LoadPathFromBrx();
extern "C" void PostPathLoad();
extern "C" void GoalPatrol_Init();
extern "C" void GoalPatrol_Activate();
extern "C" void GoalPatrol_Deactivate();
extern "C" void GoalPatrol_Update();
extern "C" void InitPatrolGuard();
extern "C" void PostPatrolGuardLoad();
extern "C" void HandlePatrolGuardMessage();
extern "C" void func_0014B290();
extern "C" void func_0014B460();
extern "C" void func_0014FAC8();
extern "C" void func_0014FAF8();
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
extern "C" void SO_OnPoolClaim();
extern "C" void func_001CB5C8();
extern "C" void SO_OnPoolRelease();
extern "C" void Goal_Init();
extern "C" void Goal_Update();
extern "C" void func_001EEFA0();
extern "C" void func_001EEFB8();
extern "C" void SetGuardHide();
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
extern "C" void CloneXfmXfRef();
extern "C" void PxfGetXfmLocal();

// data-ok: retail's bytes at 0X2CC1C0
void *g_vtableGoalMurrayAi[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidC6, 0, (void *)Goal_Init, 0, (void *)GoalMurrayHold_Activate, 0, (void *)GoalMurrayHold_Deactivate, 0, (void *)GoalMurrayAi_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2CC240
void *g_vtableGoalPartnerAttackSly[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidC5, 0, (void *)GoalPartnerAttackSly_Init, 0, (void *)GoalPartnerAttackSly_Activate, 0, (void *)GoalPartnerAttackSly_Deactivate, 0, (void *)GoalPartnerAttackSly_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)GoalPartnerAttackSly_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2CC2C0
void *g_vtableGoalPartnerAttackBentley[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidC4, 0, (void *)GoalPartnerAttackBentley_Init, 0, (void *)GoalPartnerAttackBentley_Activate, 0, (void *)GoalPartnerAttackBentley_Deactivate, 0, (void *)GoalPartnerAttackBentley_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)GoalPartnerAttackBentley_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2CC340
void *g_vtableGoalPartnerAttackMurray[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidC3, 0, (void *)GoalPartnerAttackMurray_Init, 0, (void *)GoalPartnerAttackMurray_Activate, 0, (void *)GoalPartnerAttackMurray_Deactivate, 0, (void *)GoalPartnerAttackMurray_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)GoalPartnerAttackMurray_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2CC3C0
void *g_vtableGoalPartnerFollow[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidC2, 0, (void *)GoalPartnerFollow_Init, 0, (void *)GoalPartnerFollow_Activate, 0, (void *)GoalPartnerFollow_Deactivate, 0, (void *)GoalPartnerFollow_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2CC440
void *D_002CC440[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidC1, 0, (void *)GoalGotoPos_Init, 0, (void *)GoalGotoPos_Activate, 0, (void *)Goal_Deactivate, 0, (void *)Goal_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2CC4C0
void *g_vtableGoalFollowCrvVjoy[34] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoGoalFollowCrvVjoy, 0, (void *)GoalFollowCrvVjoy_Init, 0, (void *)GoalFollowCrvVjoy_Activate, 0, (void *)Goal_Deactivate, 0, (void *)GoalFollowCrvVjoy_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)GoalFollowCrvVjoy_FillVjoy, 0, (void *)GoalFollowCrv_SetState, 0, 0};

// data-ok: retail's bytes at 0X2CC548
void *g_vtableWipe[154] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleWipeMessage, 0, (void *)PclassinfoWipe, 0, (void *)InitWipe, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)RemoveSoLoHierarchy, 0, (void *)UpdateSoRoot, 0, (void *)CSo_LoadFromBrx, 0, (void *)PostWipeLoad, 0, (void *)UpdateWipeState, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderSoSelf, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveSoHierarchy, 0, (void *)AddSoHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)SO_OnPoolClaim, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)CSo_Clone, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)AdjustSoNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)QueueSoContactCallback, 0, (void *)func_001F4FA8, 0, (void *)func_001F5990, 0, (void *)FIgnoreSoIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)AddSoGravityAcceleration, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbSoWkr, 0, 0};

// data-ok: retail's bytes at 0X2CC7B0
void *g_vtableVolbtn[104] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoVolbtn, 0, (void *)InitVolbtn, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetXfmParent, 0, (void *)AddLoHierarchy, 0, (void *)RemoveVolbtn, 0, (void *)UpdateLoRoot, 0, (void *)LoadVolbtnFromBrx__FP6VOLBTNP14BufferedStream, 0, (void *)CVolbtn_PostLoad, 0, (void *)UpdateVolbtn, 0, (void *)func_001A5E80, 0, (void *)func_0022FBD8, 0, (void *)func_001A5ED8, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)RemoveAloHierarchy, 0, (void *)AddLoGrfEntry, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)TranslateXfmToPos, 0, (void *)RotateXfmToMat, 0, (void *)GetXfmMatWorld, 0, (void *)PxfGetXfmLocal, 0, (void *)GetXfmVelocity, 0, (void *)GetXfmAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)ApplyXfmProxy, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)CloneVolbtn__FP6VOLBTNT0, 0, (void *)SetLoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, (void *)FUN_0012a860, 0, (void *)CloneXfmXfRef, 0, 0};

// data-ok: retail's bytes at 0X2CC950
void *g_vtableButton[154] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoButton, 0, (void *)InitButton, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)RemoveButton, 0, (void *)UpdateSoRoot, 0, (void *)LoadButtonFromBrx, 0, (void *)PostButtonLoad, 0, (void *)UpdateButton, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderSoSelf, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveSoHierarchy, 0, (void *)AddSoHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)SO_OnPoolClaim, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)CloneButton, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)AdjustSoNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)QueueSoContactCallback, 0, (void *)func_001F4FA8, 0, (void *)func_001F5990, 0, (void *)FIgnoreSoIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)AddSoGravityAcceleration, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbButtonWkr, 0, 0};

// data-ok: retail's bytes at 0X2CCBB8
void *D_002CCBB8[182] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandlePatrolGuardMessage, 0, (void *)PclassinfoPatrolGuard, 0, (void *)InitPatrolGuard, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)RemoveStepguardLoHierarchy, 0, (void *)UpdateSoRoot, 0, (void *)LoadStepFromBrx, 0, (void *)PostPatrolGuardLoad, 0, (void *)UpdateGuard, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderStepguardSelf, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveStepguardHierarchy, 0, (void *)AddStepguardHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)OnGuardAdd, 0, (void *)OnGuardRemove, 0, (void *)CReturnZeroLo, 0, (void *)TranslateStepToPos, 0, (void *)RotateStepToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchStepOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)CloneGuard, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)RemoveStepBaseXp, 0, (void *)AdjustStepNewXp, 0, (void *)func_001F4FB8, 0, (void *)AdjustStepXpVelocity, 0, (void *)AdjustStepXps, 0, (void *)AddGuardPathAxisXps, 0, (void *)AddStepCustomXps, 0, (void *)NGuardIgnoreIntersection, 0, (void *)FIsSoLocked, 0, (void *)CgeomExtraStep, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)PresetStepAccel, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbGuardWkr, 0, (void *)FIsGuardInvulnerable, 0, (void *)NGuardAlertLevel, 0, (void *)OnPoActive, 0, (void *)SetPoPlayable, 0, (void *)FIsPoAvailable, 0, (void *)SendPoHealthPowerMessage, 0, (void *)AddStepAxisXps, 0, (void *)RetainAloSmKinds, 0, (void *)ReleaseAloSmKinds, 0, (void *)GrfGuardCustomXps, 0, (void *)func_0014B460, 0, (void *)SetGuardHide, 0, (void *)func_0014B290, 0, (void *)FCanGuardSenseStimulus, 0, 0};

// data-ok: retail's bytes at 0X2CCE90
void *D_002CCE90[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PvtGetCidB6, 0, (void *)GoalPatrol_Init, 0, (void *)GoalPatrol_Activate, 0, (void *)GoalPatrol_Deactivate, 0, (void *)GoalPatrol_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2CCF10
void *D_002CCF10[100] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoPath, 0, (void *)InitLo, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetLoParent, 0, (void *)AddLoHierarchy, 0, (void *)RemoveLoHierarchy, 0, (void *)UpdateLoRoot, 0, (void *)LoadPathFromBrx, 0, (void *)PostPathLoad, 0, (void *)UpdateLo, 0, (void *)func_001A5E80, 0, (void *)func_0022FBD8, 0, (void *)func_001A5ED8, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)RemoveAloHierarchy, 0, (void *)AddLoGrfEntry, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)func_001A6110, 0, (void *)func_001A6118, 0, (void *)LO_PmatWorld, 0, (void *)PxfLoIdentity, 0, (void *)VecLoVelocity, 0, (void *)VecLoAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)bevy_world_loads_b5_apply_xform, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)CLo_Clone, 0, (void *)SetLoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, 0};

// data-ok: retail's bytes at 0X2CD0A0
void *D_002CD0A0[182] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleStepguardMessage, 0, (void *)func_00113E10, 0, (void *)func_0014FAC8, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)RemoveStepguardLoHierarchy, 0, (void *)UpdateSoRoot, 0, (void *)LoadStepFromBrx, 0, (void *)PostGuardLoad, 0, (void *)func_0014FAF8, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderStepguardSelf, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveStepguardHierarchy, 0, (void *)AddStepguardHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)OnGuardAdd, 0, (void *)OnGuardRemove, 0, (void *)CReturnZeroLo, 0, (void *)TranslateStepToPos, 0, (void *)RotateStepToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchStepOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)CloneGuard, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)RemoveStepBaseXp, 0, (void *)AdjustStepNewXp, 0, (void *)func_001F4FB8, 0, (void *)AdjustStepXpVelocity, 0, (void *)AdjustStepXps, 0, (void *)AddGuardPathAxisXps, 0, (void *)AddStepCustomXps, 0, (void *)NGuardIgnoreIntersection, 0, (void *)FIsSoLocked, 0, (void *)CgeomExtraStep, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)PresetStepAccel, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbGuardWkr, 0, (void *)FIsGuardInvulnerable, 0, (void *)NGuardAlertLevel, 0, (void *)OnPoActive, 0, (void *)SetPoPlayable, 0, (void *)FIsPoAvailable, 0, (void *)SendPoHealthPowerMessage, 0, (void *)AddStepAxisXps, 0, (void *)RetainAloSmKinds, 0, (void *)ReleaseAloSmKinds, 0, (void *)GrfGuardCustomXps, 0, (void *)FIsGuardWkrLethal, 0, (void *)SetGuardHide, 0, (void *)PloPickGuardTarget, 0, (void *)FCanGuardSenseStimulus, 0, 0};
