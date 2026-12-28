// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2D4820-0X2D7468 (piece data/new_100008_2d4820), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern "C" void ALO_SetCloneId();
extern "C" void AddCrv();
extern "C" void AddLo();
extern "C" void AddLoHierarchy();
extern "C" void AddPzlinkHierarchy();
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
extern "C" void CPathZone_LoadFromBrx();
extern "C" void CReturnZeroLo();
extern "C" void CSo_Clone();
extern "C" void CSo_LoadFromBrx();
extern "C" void CgeomExtraStep();
extern "C" void ClearLoGrfField();
extern "C" void CloneAloHierarchy();
extern "C" void CloneGuard();
extern "C" void CloneLoVirtual();
extern "C" void ClonePipe();
extern "C" void ClonePo();
extern "C" void ClonePool_AddLoGrfEntry();
extern "C" void ClonePool_RemoveLoGrfEntry();
extern "C" void CloneXfm();
extern "C" void EnterZoneScriptBeh();
extern "C" void ExitZoneScriptBeh();
extern "C" void FAbsorbDprizeWkr();
extern "C" void FAbsorbGuardWkr();
extern "C" void FAbsorbSoWkr();
extern "C" void FIgnoreSoIntersection();
extern "C" void FInvulnerablePo();
extern "C" void FIsGuardInvulnerable();
extern "C" void FIsGuardWkrLethal();
extern "C" void FIsSoLocked();
extern "C" void FPointInAloParts();
extern "C" void FReturnFalseLo();
extern "C" void FUN_0012a860();
extern "C" void GetSoAngularVelocityVec();
extern "C" void GetSoCpdefi__FP2SOfP6CPDEFI();
extern "C" void GetSoVelocityVec();
extern "C" void GetXfmAngularVelocity();
extern "C" void GetXfmMatWorld();
extern "C" void GetXfmVelocity();
extern "C" void Goal_FHandleMessage();
extern "C" void Goal_FillVjoy();
extern "C" void GrfGuardCustomXps();
extern "C" void HandleLoMessage();
extern "C" void HandleLoSpliceEvent();
extern "C" void HandlePoMessage();
extern "C" void HandleStepguardMessage();
extern "C" void InitCoin__FP4COIN();
extern "C" void InitDprize();
extern "C" void InitPathzone();
extern "C" void InitPipe__FP4PIPE();
extern "C" void InitPo();
extern "C" void InitPzlink();
extern "C" void InitSo();
extern "C" void InitStgSwitch();
extern "C" void InitZoneScriptBeh();
extern "C" void LO_PmatWorld();
extern "C" void LO_SetCloneId();
extern "C" void LoadCoinFromBrx();
extern "C" void LoadCrvFromBrx();
extern "C" void LoadDprizeFromBrx();
extern "C" void LoadLoFromBrx();
extern "C" void LoadPoFromBrx();
extern "C" void LoadStepFromBrx();
extern "C" void LoadStgSwitchFromBrx();
extern "C" void LoadXfmFromBrx();
extern "C" void MatchSoOtherObject();
extern "C" void NGuardAlertLevel();
extern "C" void Obstacle_AddLoHierarchy();
extern "C" void Obstacle_Clone();
extern "C" void Obstacle_Init();
extern "C" void Obstacle_LoadFromBrx();
extern "C" void Obstacle_PostLoad();
extern "C" void Obstacle_RemoveLoHierarchy();
extern "C" void OnGuardAdd();
extern "C" void OnGuardRemove();
extern "C" void OnLoAdd__FP2LO();
extern "C" void OnPoActive();
extern "C" void Pipe_AddLoGrfEntry();
extern "C" void Pipe_PostLoLoad();
extern "C" void Pipe_RemoveLoGrfEntry();
extern "C" void PmatWorldSo();
extern "C" void PostClueLoad();
extern "C" void PostCrvLoad();
extern "C" void PostDprizeLoad();
extern "C" void PostGuardLoad();
extern "C" void PostLoLoad();
extern "C" void PostLoMessage();
extern "C" void PostPrizeSpewerLoad();
extern "C" void PostPzlinkLoad();
extern "C" void PostScriptMessage();
extern "C" void PostSoLoad();
extern "C" void PoxaAllocSo();
extern "C" void PresetStepAccel();
extern "C" void ProjectDprizeTransform();
extern "C" void ProjectSoTransform();
extern "C" void PxfFromAloRef();
extern "C" void ReleaseAloSmKinds();
extern "C" void RemoveAloHierarchy();
extern "C" void RemoveCrv();
extern "C" void RemoveLo();
extern "C" void RemoveLoHierarchy();
extern "C" void RemovePzlinkHierarchy();
extern "C" void RemoveSoLoHierarchy();
extern "C" void RemoveStepguardHierarchy();
extern "C" void RenderDprizeAll();
extern "C" void RenderPrizeSpewer();
extern "C" void RenderStepguardSelf();
extern "C" void RetainAloSmKinds();
extern "C" void RotateSoToMat();
extern "C" void RotateStepToMat();
extern "C" void RotateXfmToMat();
extern "C" void RtAlo_LoadFromBrx();
extern "C" void SetCluebottleState();
extern "C" void SetCoinState();
extern "C" void SetDprizeDprizes();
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
extern "C" void UpdateCoin();
extern "C" void UpdateDprize();
extern "C" void UpdateGuard();
extern "C" void UpdateLo();
extern "C" void UpdateSo();
extern "C" void UpdateSoBounds();
extern "C" void UpdateSoRoot();
extern "C" void UpdateZoneScriptBeh();
extern "C" void bevy_physics_driver_1f9e70();
extern "C" void bevy_world_loads_b5_apply_xform();
extern "C" void func_00113A70();
extern "C" void PclassinfoClue();
extern "C" void func_00113AC0();
extern "C" void func_00113AE0();
extern "C" void PclassinfoObstacle();
extern "C" void PclassinfoPathzone();
extern "C" void PclassinfoRtAlo();
extern "C" void PclassinfoPo();
extern "C" void func_00113DD0();
extern "C" void func_00113DE0();
extern "C" void func_00113EF0();
extern "C" void func_00113FB0();
extern "C" void PclassinfoDprizeCoin();
extern "C" void func_00113FD0();
extern "C" void func_00113FE0();
extern "C" void PclassinfoCoin();
extern "C" void PclassinfoCluebottle();
extern "C" void PclassinfoStgSwitch();
extern "C" void PclassinfoPrizeSpewer();
extern "C" void PclassinfoPzlink();
extern "C" void func_001144F0();
extern "C" void func_00132B08();
extern "C" void func_00182D70();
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
extern "C" void InitZoneGuard();
extern "C" void PostZoneGuardLoad();
extern "C" void OnZoneGuardAdd();
extern "C" void UpdateZoneGuard();
extern "C" void RemoveStgSwitchHierarchy();
extern "C" void AddStgSwitchHierarchy();
extern "C" void FAbsorbStgSwitchWkr();
extern "C" void HandleStgSwitchContacts();
extern "C" void OnStgSwitchAdd();
extern "C" void RtAlo_Init();
extern "C" void RtAlo_RenderGlobsets();
extern "C" void FindPipeClosestS();
extern "C" void GetPipeFrontPos();
extern "C" void ChoosePipeRandomPos();
extern "C" void FGetPipeWrapRange();
extern "C" void func_001C3ED0();
extern "C" void FIsPoAvailable();
extern "C" void SendPoHealthPowerMessage();
extern "C" void HandleDprizeMessage();
extern "C" void InitDprizeCoin();
extern "C" void UpdateDprizeCoin();
extern "C" void SetDprizeCoinDprizes();
extern "C" void InitDprizeCharm();
extern "C" void UpdateDprizeCharm();
extern "C" void SetDprizeCharmDprizes();
extern "C" void InitDprizeKey();
extern "C" void SetDprizeKeyDprizes();
extern "C" void InitCluebottle();
extern "C" void Cluebottle_OnPoolClaim();
extern "C" void Cluebottle_OnPoolRelease();
extern "C" void InitKeypad();
extern "C" void PostKeypadLoad();
extern "C" void UpdateKeypad();
extern "C" void ClonePool_Init();
extern "C" void ClonePool_Clone();
extern "C" void SetLoGrfzonFromLo();
extern "C" void SO_OnPoolClaim();
extern "C" void func_001CB5C8();
extern "C" void SO_OnPoolRelease();
extern "C" void func_001CB908();
extern "C" void func_001CBA20();
extern "C" void func_001CBA68();
extern "C" void func_001CBAC0();
extern "C" void func_001CBB58();
extern "C" void func_001CBBA8();
extern "C" void func_001CBEB0();
extern "C" void FCanSenseStimulusWide();
extern "C" void SetGuardLookAroundPolicy();
extern "C" void ProjectCrvTransform();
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
extern "C" void Pipe_GetLo();
extern "C" void Crv13_GetLo();

// data-ok: retail's bytes at 0X2D4820
void *D_002D4820[182] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleStepguardMessage, 0, (void *)func_00113DD0, 0, (void *)InitZoneGuard, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)RemoveStepguardLoHierarchy, 0, (void *)UpdateSoRoot, 0, (void *)LoadStepFromBrx, 0, (void *)PostZoneGuardLoad, 0, (void *)UpdateZoneGuard, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderStepguardSelf, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveStepguardHierarchy, 0, (void *)AddStepguardHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)OnZoneGuardAdd, 0, (void *)OnGuardRemove, 0, (void *)CReturnZeroLo, 0, (void *)TranslateStepToPos, 0, (void *)RotateStepToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchStepOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)CloneGuard, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi__FP2SOfP6CPDEFI, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)RemoveStepBaseXp, 0, (void *)AdjustStepNewXp, 0, (void *)func_001F4FB8, 0, (void *)AdjustStepXpVelocity, 0, (void *)AdjustStepXps, 0, (void *)AddGuardPathAxisXps, 0, (void *)AddStepCustomXps, 0, (void *)NGuardIgnoreIntersection, 0, (void *)FIsSoLocked, 0, (void *)CgeomExtraStep, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)PresetStepAccel, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbGuardWkr, 0, (void *)FIsGuardInvulnerable, 0, (void *)NGuardAlertLevel, 0, (void *)OnPoActive, 0, (void *)SetPoPlayable, 0, (void *)FIsPoAvailable, 0, (void *)SendPoHealthPowerMessage, 0, (void *)AddStepAxisXps, 0, (void *)RetainAloSmKinds, 0, (void *)ReleaseAloSmKinds, 0, (void *)GrfGuardCustomXps, 0, (void *)FIsGuardWkrLethal, 0, (void *)SetGuardHide, 0, (void *)PloPickGuardTarget, 0, (void *)FCanGuardSenseStimulus, 0, 0};

// data-ok: retail's bytes at 0X2D4AF8
void *D_002D4AF8[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)func_001144F0, 0, (void *)InitZoneScriptBeh, 0, (void *)EnterZoneScriptBeh, 0, (void *)ExitZoneScriptBeh, 0, (void *)UpdateZoneScriptBeh, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2D4B78
void *D_002D4B78[154] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoStgSwitch, 0, (void *)InitStgSwitch, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)RemoveSoLoHierarchy, 0, (void *)UpdateSoRoot, 0, (void *)LoadStgSwitchFromBrx, 0, (void *)PostSoLoad, 0, (void *)UpdateSo, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderSoSelf, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveStgSwitchHierarchy, 0, (void *)AddStgSwitchHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)OnStgSwitchAdd, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)CSo_Clone, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi__FP2SOfP6CPDEFI, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)AdjustSoNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)HandleStgSwitchContacts, 0, (void *)func_001F4FA8, 0, (void *)func_001F5990, 0, (void *)FIgnoreSoIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)AddSoGravityAcceleration, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbStgSwitchWkr, 0, 0};

// data-ok: retail's bytes at 0X2D4DE0
void *D_002D4DE0[104] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoObstacle, 0, (void *)Obstacle_Init, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetXfmParent, 0, (void *)Obstacle_AddLoHierarchy, 0, (void *)Obstacle_RemoveLoHierarchy, 0, (void *)UpdateLoRoot, 0, (void *)Obstacle_LoadFromBrx, 0, (void *)Obstacle_PostLoad, 0, (void *)UpdateLo, 0, (void *)ProjectCrvTransform, 0, (void *)func_0022FBD8, 0, (void *)func_001A5ED8, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)RemoveAloHierarchy, 0, (void *)AddLoGrfEntry, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)TranslateXfmToPos, 0, (void *)RotateXfmToMat, 0, (void *)GetXfmMatWorld, 0, (void *)PxfGetXfmLocal, 0, (void *)GetXfmVelocity, 0, (void *)GetXfmAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)ApplyXfmProxy, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)Obstacle_Clone, 0, (void *)SetLoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, (void *)FUN_0012a860, 0, (void *)CloneXfmXfRef, 0, 0};

// data-ok: retail's bytes at 0X2D4F80
void *D_002D4F80[104] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoRtAlo, 0, (void *)RtAlo_Init, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetXfmParent, 0, (void *)AddLoHierarchy, 0, (void *)RemoveLoHierarchy, 0, (void *)UpdateLoRoot, 0, (void *)RtAlo_LoadFromBrx, 0, (void *)PostLoLoad, 0, (void *)UpdateLo, 0, (void *)func_001A5E80, 0, (void *)func_0022FBD8, 0, (void *)RtAlo_RenderGlobsets, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)RemoveAloHierarchy, 0, (void *)AddLoGrfEntry, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)TranslateXfmToPos, 0, (void *)RotateXfmToMat, 0, (void *)GetXfmMatWorld, 0, (void *)PxfGetXfmLocal, 0, (void *)GetXfmVelocity, 0, (void *)GetXfmAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)ApplyXfmProxy, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)CloneXfm, 0, (void *)SetLoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, (void *)FUN_0012a860, 0, (void *)CloneXfmXfRef, 0, 0};

// data-ok: retail's bytes at 0X2D5120
void *D_002D5120[100] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoPzlink, 0, (void *)InitPzlink, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetLoParent, 0, (void *)AddPzlinkHierarchy, 0, (void *)RemovePzlinkHierarchy, 0, (void *)UpdateLoRoot, 0, (void *)LoadLoFromBrx, 0, (void *)PostPzlinkLoad, 0, (void *)UpdateLo, 0, (void *)func_001A5E80, 0, (void *)func_0022FBD8, 0, (void *)func_001A5ED8, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)RemoveAloHierarchy, 0, (void *)AddLoGrfEntry, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)func_001A6110, 0, (void *)func_001A6118, 0, (void *)LO_PmatWorld, 0, (void *)PxfLoIdentity, 0, (void *)VecLoVelocity, 0, (void *)VecLoAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)bevy_world_loads_b5_apply_xform, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)CLo_Clone, 0, (void *)SetLoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, 0};

// data-ok: retail's bytes at 0X2D52B0
void *D_002D52B0[104] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoPathzone, 0, (void *)InitPathzone, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetXfmParent, 0, (void *)AddLoHierarchy, 0, (void *)RemoveLoHierarchy, 0, (void *)UpdateLoRoot, 0, (void *)CPathZone_LoadFromBrx, 0, (void *)PostLoLoad, 0, (void *)UpdateLo, 0, (void *)func_001A5E80, 0, (void *)func_0022FBD8, 0, (void *)func_001A5ED8, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)RemoveAloHierarchy, 0, (void *)AddLoGrfEntry, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)TranslateXfmToPos, 0, (void *)RotateXfmToMat, 0, (void *)GetXfmMatWorld, 0, (void *)PxfGetXfmLocal, 0, (void *)GetXfmVelocity, 0, (void *)GetXfmAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)ApplyXfmProxy, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)CloneXfm, 0, (void *)SetLoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, (void *)FUN_0012a860, 0, (void *)CloneXfmXfRef, 0, 0};

// data-ok: retail's bytes at 0X2D5450
void *D_002D5450[154] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoPrizeSpewer, 0, (void *)InitSo, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)RemoveSoLoHierarchy, 0, (void *)UpdateSoRoot, 0, (void *)CSo_LoadFromBrx, 0, (void *)PostPrizeSpewerLoad, 0, (void *)UpdateSo, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderPrizeSpewer, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveSoHierarchy, 0, (void *)AddSoHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)SO_OnPoolClaim, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)CSo_Clone, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi__FP2SOfP6CPDEFI, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)AdjustSoNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)QueueSoContactCallback, 0, (void *)func_001F4FA8, 0, (void *)func_001F5990, 0, (void *)FIgnoreSoIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)AddSoGravityAcceleration, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbSoWkr, 0, 0};

// data-ok: retail's bytes at 0X2D56B8
void *D_002D56B8[16] = {(void *)0xfe70, 0, (void *)0xfe70, (void *)FGetPipeWrapRange, (void *)0xfe70, (void *)FindPipeClosestS, (void *)0xfe70, (void *)GetPipeFrontPos, 0, (void *)func_00182D70, (void *)0xfe70, (void *)ChoosePipeRandomPos, (void *)0xfe70, (void *)Pipe_GetLo, 0, 0};

// data-ok: retail's bytes at 0X2D56F8
void *D_002D56F8[104] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)func_00113AC0, 0, (void *)InitPipe__FP4PIPE, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetXfmParent, 0, (void *)AddLoHierarchy, 0, (void *)RemoveLoHierarchy, 0, (void *)UpdateLoRoot, 0, (void *)LoadCrvFromBrx, 0, (void *)PostCrvLoad, 0, (void *)UpdateLo, 0, (void *)ProjectCrvTransform, 0, (void *)func_0022FBD8, 0, (void *)func_001A5ED8, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)RemoveCrv, 0, (void *)AddCrv, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)TranslateXfmToPos, 0, (void *)RotateXfmToMat, 0, (void *)GetXfmMatWorld, 0, (void *)PxfGetXfmLocal, 0, (void *)GetXfmVelocity, 0, (void *)GetXfmAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)ApplyXfmProxy, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)ClonePipe, 0, (void *)SetLoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, (void *)FUN_0012a860, 0, (void *)CloneXfmXfRef, 0, 0};

// data-ok: retail's bytes at 0X2D5898
void *D_002D5898[166] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandlePoMessage, 0, (void *)PclassinfoPo, 0, (void *)InitPo, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)RemoveSoLoHierarchy, 0, (void *)UpdateSoRoot, 0, (void *)LoadPoFromBrx, 0, (void *)PostSoLoad, 0, (void *)UpdateSo, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderSoSelf, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveSoHierarchy, 0, (void *)AddSoHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)SO_OnPoolClaim, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)ClonePo, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi__FP2SOfP6CPDEFI, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)AdjustSoNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)QueueSoContactCallback, 0, (void *)func_001F4FA8, 0, (void *)func_001F5990, 0, (void *)FIgnoreSoIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)AddSoGravityAcceleration, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbSoWkr, 0, (void *)FInvulnerablePo, 0, (void *)func_001C3ED0, 0, (void *)OnPoActive, 0, (void *)SetPoPlayable, 0, (void *)FIsPoAvailable, 0, (void *)SendPoHealthPowerMessage, 0, 0};

// data-ok: retail's bytes at 0X2D5B30
void *D_002D5B30[166] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandlePoMessage, 0, (void *)func_00113EF0, 0, (void *)InitKeypad, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)RemoveSoLoHierarchy, 0, (void *)UpdateSoRoot, 0, (void *)LoadPoFromBrx, 0, (void *)PostKeypadLoad, 0, (void *)UpdateKeypad, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderSoSelf, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveSoHierarchy, 0, (void *)AddSoHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)SO_OnPoolClaim, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)ClonePo, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi__FP2SOfP6CPDEFI, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)AdjustSoNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)QueueSoContactCallback, 0, (void *)func_001F4FA8, 0, (void *)func_001F5990, 0, (void *)FIgnoreSoIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)AddSoGravityAcceleration, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbSoWkr, 0, (void *)FInvulnerablePo, 0, (void *)func_001C3ED0, 0, (void *)OnPoActive, 0, (void *)SetPoPlayable, 0, (void *)FIsPoAvailable, 0, (void *)SendPoHealthPowerMessage, 0, 0};

// data-ok: retail's bytes at 0X2D5DC8
void *D_002D5DC8[104] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoClue, 0, (void *)ClonePool_Init, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetXfmParent, 0, (void *)AddLoHierarchy, 0, (void *)RemoveLoHierarchy, 0, (void *)UpdateLoRoot, 0, (void *)LoadXfmFromBrx, 0, (void *)PostClueLoad, 0, (void *)UpdateLo, 0, (void *)func_001A5E80, 0, (void *)func_0022FBD8, 0, (void *)func_001A5ED8, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)RemoveAloHierarchy, 0, (void *)ClonePool_AddLoGrfEntry, 0, (void *)ClonePool_RemoveLoGrfEntry, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)TranslateXfmToPos, 0, (void *)RotateXfmToMat, 0, (void *)GetXfmMatWorld, 0, (void *)PxfGetXfmLocal, 0, (void *)GetXfmVelocity, 0, (void *)GetXfmAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)ApplyXfmProxy, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)ClonePool_Clone, 0, (void *)SetLoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, (void *)FUN_0012a860, 0, (void *)CloneXfmXfRef, 0, 0};

// data-ok: retail's bytes at 0X2D5F68
void *D_002D5F68[156] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleDprizeMessage, 0, (void *)PclassinfoCluebottle, 0, (void *)InitCluebottle, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)RemoveSoLoHierarchy, 0, (void *)UpdateSoRoot, 0, (void *)LoadDprizeFromBrx, 0, (void *)PostDprizeLoad, 0, (void *)UpdateDprize, 0, (void *)ProjectDprizeTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderDprizeAll, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveSoHierarchy, 0, (void *)AddSoHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)Cluebottle_OnPoolClaim, 0, (void *)Cluebottle_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)CSo_Clone, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi__FP2SOfP6CPDEFI, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)AdjustSoNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)QueueSoContactCallback, 0, (void *)func_001F4FA8, 0, (void *)func_001F5990, 0, (void *)FIgnoreSoIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)AddSoGravityAcceleration, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbDprizeWkr, 0, (void *)SetCluebottleState, 0, 0};

// data-ok: retail's bytes at 0X2D61D8
void *D_002D61D8[156] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleDprizeMessage, 0, (void *)PclassinfoCoin, 0, (void *)InitCoin__FP4COIN, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)RemoveSoLoHierarchy, 0, (void *)UpdateSoRoot, 0, (void *)LoadCoinFromBrx, 0, (void *)PostDprizeLoad, 0, (void *)UpdateCoin, 0, (void *)ProjectDprizeTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderDprizeAll, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveSoHierarchy, 0, (void *)AddSoHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)SO_OnPoolClaim, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)CSo_Clone, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi__FP2SOfP6CPDEFI, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)AdjustSoNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)QueueSoContactCallback, 0, (void *)func_001F4FA8, 0, (void *)func_001F5990, 0, (void *)FIgnoreSoIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)AddSoGravityAcceleration, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbDprizeWkr, 0, (void *)SetCoinState, 0, 0};

// data-ok: retail's bytes at 0X2D6448
void *D_002D6448[156] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleDprizeMessage, 0, (void *)func_00113FD0, 0, (void *)InitDprizeKey, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)RemoveSoLoHierarchy, 0, (void *)UpdateSoRoot, 0, (void *)LoadDprizeFromBrx, 0, (void *)PostDprizeLoad, 0, (void *)UpdateDprize, 0, (void *)ProjectDprizeTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderDprizeAll, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveSoHierarchy, 0, (void *)AddSoHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)SO_OnPoolClaim, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)CSo_Clone, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi__FP2SOfP6CPDEFI, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)AdjustSoNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)QueueSoContactCallback, 0, (void *)func_001F4FA8, 0, (void *)func_001F5990, 0, (void *)FIgnoreSoIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)AddSoGravityAcceleration, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbDprizeWkr, 0, (void *)SetDprizeKeyDprizes, 0, 0};

// data-ok: retail's bytes at 0X2D66B8
void *D_002D66B8[156] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleDprizeMessage, 0, (void *)func_00113FE0, 0, (void *)InitDprizeCharm, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)RemoveSoLoHierarchy, 0, (void *)UpdateSoRoot, 0, (void *)LoadDprizeFromBrx, 0, (void *)PostDprizeLoad, 0, (void *)UpdateDprizeCharm, 0, (void *)ProjectDprizeTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderDprizeAll, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveSoHierarchy, 0, (void *)AddSoHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)SO_OnPoolClaim, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)CSo_Clone, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi__FP2SOfP6CPDEFI, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)AdjustSoNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)QueueSoContactCallback, 0, (void *)func_001F4FA8, 0, (void *)func_001F5990, 0, (void *)FIgnoreSoIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)AddSoGravityAcceleration, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbDprizeWkr, 0, (void *)SetDprizeCharmDprizes, 0, 0};

// data-ok: retail's bytes at 0X2D6928
void *D_002D6928[312] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleDprizeMessage, 0, (void *)PclassinfoDprizeCoin, 0, (void *)InitDprizeCoin, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)RemoveSoLoHierarchy, 0, (void *)UpdateSoRoot, 0, (void *)LoadDprizeFromBrx, 0, (void *)PostDprizeLoad, 0, (void *)UpdateDprizeCoin, 0, (void *)ProjectDprizeTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderDprizeAll, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveSoHierarchy, 0, (void *)AddSoHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)SO_OnPoolClaim, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)CSo_Clone, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi__FP2SOfP6CPDEFI, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)AdjustSoNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)QueueSoContactCallback, 0, (void *)func_001F4FA8, 0, (void *)func_001F5990, 0, (void *)FIgnoreSoIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)AddSoGravityAcceleration, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbDprizeWkr, 0, (void *)SetDprizeCoinDprizes, 0, 0, 0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleDprizeMessage, 0, (void *)func_00113FB0, 0, (void *)InitDprize, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)RemoveSoLoHierarchy, 0, (void *)UpdateSoRoot, 0, (void *)LoadDprizeFromBrx, 0, (void *)PostDprizeLoad, 0, (void *)UpdateDprize, 0, (void *)ProjectDprizeTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderDprizeAll, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveSoHierarchy, 0, (void *)AddSoHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)SO_OnPoolClaim, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)CSo_Clone, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi__FP2SOfP6CPDEFI, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)AdjustSoNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)QueueSoContactCallback, 0, (void *)func_001F4FA8, 0, (void *)func_001F5990, 0, (void *)FIgnoreSoIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)AddSoGravityAcceleration, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbDprizeWkr, 0, (void *)SetDprizeDprizes, 0, 0};

// data-ok: retail's bytes at 0X2D6E08
void *D_002D6E08[104] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)func_00113A70, 0, (void *)ClonePool_Init, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetXfmParent, 0, (void *)AddLoHierarchy, 0, (void *)RemoveLoHierarchy, 0, (void *)UpdateLoRoot, 0, (void *)LoadXfmFromBrx, 0, (void *)PostLoLoad, 0, (void *)UpdateLo, 0, (void *)func_001A5E80, 0, (void *)func_0022FBD8, 0, (void *)func_001A5ED8, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)RemoveAloHierarchy, 0, (void *)ClonePool_AddLoGrfEntry, 0, (void *)ClonePool_RemoveLoGrfEntry, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)TranslateXfmToPos, 0, (void *)RotateXfmToMat, 0, (void *)GetXfmMatWorld, 0, (void *)PxfGetXfmLocal, 0, (void *)GetXfmVelocity, 0, (void *)GetXfmAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)ApplyXfmProxy, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)ClonePool_Clone, 0, (void *)SetLoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, (void *)FUN_0012a860, 0, (void *)CloneXfmXfRef, 0, 0};

// data-ok: retail's bytes at 0X2D6FA8
void *D_002D6FA8[16] = {(void *)0xfe70, 0, (void *)0xfe70, (void *)func_001CBA68, (void *)0xfe70, (void *)func_001CBAC0, (void *)0xfe70, (void *)func_001CBB58, 0, (void *)func_00182D70, (void *)0xfe70, (void *)func_001CBBA8, (void *)0xfe70, (void *)Crv13_GetLo, 0, 0};

// data-ok: retail's bytes at 0X2D6FE8
void *D_002D6FE8[104] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)func_00113AE0, 0, (void *)func_001CB908, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetXfmParent, 0, (void *)AddLoHierarchy, 0, (void *)RemoveLoHierarchy, 0, (void *)UpdateLoRoot, 0, (void *)LoadCrvFromBrx, 0, (void *)Pipe_PostLoLoad, 0, (void *)UpdateLo, 0, (void *)ProjectCrvTransform, 0, (void *)func_0022FBD8, 0, (void *)func_001A5ED8, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)Pipe_RemoveLoGrfEntry, 0, (void *)Pipe_AddLoGrfEntry, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)TranslateXfmToPos, 0, (void *)RotateXfmToMat, 0, (void *)GetXfmMatWorld, 0, (void *)PxfGetXfmLocal, 0, (void *)GetXfmVelocity, 0, (void *)GetXfmAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)ApplyXfmProxy, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)func_001CBA20, 0, (void *)SetLoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, (void *)FUN_0012a860, 0, (void *)CloneXfmXfRef, 0, 0};

// data-ok: retail's bytes at 0X2D7188
void *D_002D7188[184] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleStepguardMessage, 0, (void *)func_00113DE0, 0, (void *)func_001CBEB0, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)RemoveStepguardLoHierarchy, 0, (void *)UpdateSoRoot, 0, (void *)LoadStepFromBrx, 0, (void *)PostGuardLoad, 0, (void *)UpdateGuard, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderStepguardSelf, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveStepguardHierarchy, 0, (void *)AddStepguardHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)OnGuardAdd, 0, (void *)OnGuardRemove, 0, (void *)CReturnZeroLo, 0, (void *)TranslateStepToPos, 0, (void *)RotateStepToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchStepOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)CloneGuard, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi__FP2SOfP6CPDEFI, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)RemoveStepBaseXp, 0, (void *)AdjustStepNewXp, 0, (void *)func_001F4FB8, 0, (void *)AdjustStepXpVelocity, 0, (void *)AdjustStepXps, 0, (void *)AddGuardPathAxisXps, 0, (void *)AddStepCustomXps, 0, (void *)NGuardIgnoreIntersection, 0, (void *)FIsSoLocked, 0, (void *)CgeomExtraStep, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)PresetStepAccel, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbGuardWkr, 0, (void *)FIsGuardInvulnerable, 0, (void *)NGuardAlertLevel, 0, (void *)OnPoActive, 0, (void *)SetPoPlayable, 0, (void *)FIsPoAvailable, 0, (void *)SendPoHealthPowerMessage, 0, (void *)AddStepAxisXps, 0, (void *)RetainAloSmKinds, 0, (void *)ReleaseAloSmKinds, 0, (void *)GrfGuardCustomXps, 0, (void *)FIsGuardWkrLethal, 0, (void *)SetGuardHide, 0, (void *)PloPickGuardTarget, 0, (void *)FCanSenseStimulusWide, 0, (void *)SetGuardLookAroundPolicy, 0, 0};
