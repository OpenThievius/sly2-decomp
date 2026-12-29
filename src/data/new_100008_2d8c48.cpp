// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2D8C48-0X2D9BE0 (piece data/new_100008_2d8c48), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern "C" void ALO_SetCloneId();
extern "C" void AddLo();
extern "C" void AddLoHierarchy();
extern "C" void AddSoGravityAcceleration();
extern "C" void AddSoLoHierarchy();
extern "C" void AddSoWaterAcceleration();
extern "C" void AdjustSoXpVelocity();
extern "C" void ApplyXfmProxy();
extern "C" void CLo_Clone();
extern "C" void CReturnZeroLo();
extern "C" void CSeq_Clone();
extern "C" void CSeq_LoadFromBrx();
extern "C" void CSm_LoadFromBrx();
extern "C" void CSo_Clone();
extern "C" void CSo_LoadFromBrx();
extern "C" void ClearLoGrfField();
extern "C" void CloneAloHierarchy();
extern "C" void CloneCrv();
extern "C" void CloneLoVirtual();
extern "C" void CloneSaa();
extern "C" void FAbsorbSoWkr();
extern "C" void FIgnoreSoIntersection();
extern "C" void FIsSoLocked();
extern "C" void FMatchesSaaOid();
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
extern "C" void Goal_Deactivate();
extern "C" void Goal_FHandleMessage();
extern "C" void Goal_FillVjoy();
extern "C" void HandleLoMessage();
extern "C" void HandleLoSpliceEvent();
extern "C" void HandleSmaMessage();
extern "C" void InitCircler__FP7CIRCLERP4SAAF();
extern "C" void InitCrv();
extern "C" void InitEyes__FP4EYESP4SAAF();
extern "C" void InitJsg();
extern "C" void InitLoop__FP4LOOPP4SAAF();
extern "C" void InitPingpong__FP8PINGPONGP4SAAF();
extern "C" void InitSaa();
extern "C" void InitScroller__FP8SCROLLERP4SAAF();
extern "C" void InitSm();
extern "C" void InitSo();
extern "C" void LO_PmatWorld();
extern "C" void LO_SetCloneId();
extern "C" void LoadCrvFromBrx();
extern "C" void MatchSoOtherObject();
extern "C" void OnLoAdd__FP2LO();
extern "C" void PartHandle_AddRef();
extern "C" void PmatWorldSo();
extern "C" void PostLoLoad();
extern "C" void PostLoMessage();
extern "C" void PostScriptMessage();
extern "C" void PostSmLoad();
extern "C" void PostSoLoad();
extern "C" void PoxaAllocSo();
extern "C" void ProjectSoTransform();
extern "C" void PsaiFromEyesShd__FP4EYESP3SHD();
extern "C" void PxfFromAloRef();
extern "C" void RemoveAloHierarchy();
extern "C" void RemoveLo();
extern "C" void RemoveLoHierarchy();
extern "C" void RemoveSoLoHierarchy();
extern "C" void RotateSoToMat();
extern "C" void RotateXfmToMat();
extern "C" void SendSmaMessage();
extern "C" void SetLoGrfField();
extern "C" void SetLoParent();
extern "C" void SetLoPosMatFromLo();
extern "C" void SetLoPosMatFromXf();
extern "C" void SetSoAngularVelocityVec();
extern "C" void SetSoParent();
extern "C" void SetSoVelocityVec();
extern "C" void SetXfmParent();
extern "C" void Sm_Release();
extern "C" void Sma_AddRef();
extern "C" void Sma_Release();
extern "C" void TranslateSoToPos();
extern "C" void TranslateXfmToPos();
extern "C" void UCompleteCircler__FP7CIRCLER();
extern "C" void UCompleteLoop__FP4LOOP();
extern "C" void UCompletePingpong__FP8PINGPONG();
extern "C" void UCompleteSaa__FP3SAA();
extern "C" void UCompleteScroller__FP8SCROLLER();
extern "C" void UpdateAloXfWorldHierarchy();
extern "C" void UpdateCircler__FP7CIRCLERf();
extern "C" void UpdateEyes__FP4EYESf();
extern "C" void UpdateJsg();
extern "C" void UpdateLo();
struct LOOP;
void UpdateLoop(LOOP *ploop, float dt);
struct PINGPONG;
void UpdatePingpong(PINGPONG *ppingpong, float dt);
extern "C" void UpdateScroller__FP8SCROLLERf();
struct SHUFFLE;
void UpdateShuffle(SHUFFLE *pshuffle, float dt);
extern "C" void UpdateSo();
extern "C" void UpdateSoBounds();
extern "C" void UpdateSoRoot();
extern "C" void bevy_gfx_screen_C2d9500_v15();
extern "C" void bevy_physics_driver_1f9e70();
extern "C" void bevy_world_loads_b5_apply_xform();
extern "C" void PclassinfoCrv();
extern "C" void PclassinfoSo();
extern "C" void func_00114020();
extern "C" void func_001140B0();
extern "C" void PclassinfoSm();
extern "C" void PclassinfoJsg();
extern "C" void PclassinfoSma();
extern "C" void func_001142B0();
extern "C" void PclassinfoLoop();
extern "C" void PclassinfoPingpong();
extern "C" void PclassinfoShuffle();
extern "C" void PclassinfoEyes();
extern "C" void PclassinfoScroller();
extern "C" void PclassinfoCircler();
extern "C" void func_00114350();
extern "C" void PclassinfoGoal();
extern "C" void func_00132B08();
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
extern "C" void SetLoGrfzonFromLo();
extern "C" void SO_OnPoolClaim();
extern "C" void func_001CB5C8();
extern "C" void SO_OnPoolRelease();
extern "C" void ProjectCrvTransform();
extern "C" void PostCrvSoLoad();
extern "C" void RenderCrvSo();
extern "C" void func_001EDA50();
extern "C" void Goal_Init();
extern "C" void Goal_Activate();
extern "C" void Goal_Update();
extern "C" void func_001EEFA0();
extern "C" void func_001EEFB8();
extern "C" void func_001EF850();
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
extern "C" void func_0022FBD8();
extern "C" void CloneXfmXfRef();
extern "C" void PxfGetXfmLocal();

// data-ok: retail's bytes at 0X2D8C48
void *g_vtableJsg[100] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoJsg, 0, (void *)InitJsg, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetLoParent, 0, (void *)AddLoHierarchy, 0, (void *)RemoveLoHierarchy, 0, (void *)UpdateLoRoot, 0, (void *)CSeq_LoadFromBrx, 0, (void *)PostLoLoad, 0, (void *)UpdateJsg, 0, (void *)func_001A5E80, 0, (void *)func_0022FBD8, 0, (void *)func_001A5ED8, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)RemoveAloHierarchy, 0, (void *)AddLoGrfEntry, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)func_001A6110, 0, (void *)func_001A6118, 0, (void *)LO_PmatWorld, 0, (void *)PxfLoIdentity, 0, (void *)VecLoVelocity, 0, (void *)VecLoAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)bevy_world_loads_b5_apply_xform, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)CSeq_Clone, 0, (void *)SetLoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, 0};

// data-ok: retail's bytes at 0X2D8DD8
void *D_002D8DD8[154] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)func_001140B0, 0, (void *)InitSo, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)RemoveSoLoHierarchy, 0, (void *)UpdateSoRoot, 0, (void *)CSo_LoadFromBrx, 0, (void *)PostCrvSoLoad, 0, (void *)UpdateSo, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderCrvSo, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveSoHierarchy, 0, (void *)AddSoHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)SO_OnPoolClaim, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)CSo_Clone, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)AdjustSoNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)QueueSoContactCallback, 0, (void *)func_001F4FA8, 0, (void *)func_001F5990, 0, (void *)FIgnoreSoIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)AddSoGravityAcceleration, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbSoWkr, 0, 0};

// data-ok: retail's bytes at 0X2D9040
void *g_vtableCrv[104] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoCrv, 0, (void *)InitCrv, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetXfmParent, 0, (void *)AddLoHierarchy, 0, (void *)RemoveLoHierarchy, 0, (void *)UpdateLoRoot, 0, (void *)LoadCrvFromBrx, 0, (void *)PostLoLoad, 0, (void *)UpdateLo, 0, (void *)ProjectCrvTransform, 0, (void *)func_0022FBD8, 0, (void *)func_001A5ED8, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)RemoveAloHierarchy, 0, (void *)AddLoGrfEntry, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)TranslateXfmToPos, 0, (void *)RotateXfmToMat, 0, (void *)GetXfmMatWorld, 0, (void *)PxfGetXfmLocal, 0, (void *)GetXfmVelocity, 0, (void *)GetXfmAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)ApplyXfmProxy, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)CloneCrv, 0, (void *)SetLoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, (void *)FUN_0012a860, 0, (void *)CloneXfmXfRef, 0, 0};

// data-ok: retail's bytes at 0X2D91E0
void *g_vtableCircler[24] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoCircler, 0, (void *)InitCircler__FP7CIRCLERP4SAAF, 0, (void *)UpdateCircler__FP7CIRCLERf, 0, (void *)UCompleteCircler__FP7CIRCLER, 0, (void *)FMatchesSaaOid, 0, 0};

// data-ok: retail's bytes at 0X2D9240
void *g_vtableScroller[24] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoScroller, 0, (void *)InitScroller__FP8SCROLLERP4SAAF, 0, (void *)UpdateScroller__FP8SCROLLERf, 0, (void *)UCompleteScroller__FP8SCROLLER, 0, (void *)FMatchesSaaOid, 0, 0};

// data-ok: retail's bytes at 0X2D92A0
void *g_vtableEyes[24] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoEyes, 0, (void *)InitEyes__FP4EYESP4SAAF, 0, (void *)UpdateEyes__FP4EYESf, 0, (void *)UCompleteSaa__FP3SAA, 0, (void *)PsaiFromEyesShd__FP4EYESP3SHD, 0, 0};

// data-ok: retail's bytes at 0X2D9300
void *g_vtableShuffle[24] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoShuffle, 0, (void *)CloneSaa, 0, (void *)UpdateShuffle, 0, (void *)UCompleteSaa__FP3SAA, 0, (void *)FMatchesSaaOid, 0, 0};

// data-ok: retail's bytes at 0X2D9360
void *g_vtablePingpong[24] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoPingpong, 0, (void *)InitPingpong__FP8PINGPONGP4SAAF, 0, (void *)UpdatePingpong, 0, (void *)UCompletePingpong__FP8PINGPONG, 0, (void *)FMatchesSaaOid, 0, 0};

// data-ok: retail's bytes at 0X2D93C0
void *g_vtableLoop[48] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoLoop, 0, (void *)InitLoop__FP4LOOPP4SAAF, 0, (void *)UpdateLoop, 0, (void *)UCompleteLoop__FP4LOOP, 0, (void *)FMatchesSaaOid, 0, 0, 0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)func_001142B0, 0, (void *)InitSaa, 0, (void *)func_001EDA50, 0, (void *)UCompleteSaa__FP3SAA, 0, (void *)FMatchesSaaOid, 0, 0};

// data-ok: retail's bytes at 0X2D9480
void *g_vtableGoal[32] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoGoal, 0, (void *)Goal_Init, 0, (void *)Goal_Activate, 0, (void *)Goal_Deactivate, 0, (void *)Goal_Update, 0, (void *)func_001EEFB8, 0, (void *)func_001EEFA0, 0, (void *)Goal_FHandleMessage, 0, (void *)Goal_FillVjoy, 0, 0};

// data-ok: retail's bytes at 0X2D9500
void *D_002D9500[154] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)func_00114020, 0, (void *)InitSo, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)RemoveSoLoHierarchy, 0, (void *)UpdateSoRoot, 0, (void *)CSo_LoadFromBrx, 0, (void *)func_001EF850, 0, (void *)bevy_gfx_screen_C2d9500_v15, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderSoSelf, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveSoHierarchy, 0, (void *)AddSoHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)SO_OnPoolClaim, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)CSo_Clone, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)AdjustSoNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)QueueSoContactCallback, 0, (void *)func_001F4FA8, 0, (void *)func_001F5990, 0, (void *)FIgnoreSoIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)AddSoGravityAcceleration, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbSoWkr, 0, 0};

// data-ok: retail's bytes at 0X2D9768
void *g_vtableSma[16] = {0, 0, 0, (void *)Sma_AddRef, 0, (void *)Sma_Release, 0, (void *)PostScriptMessage, 0, (void *)SendSmaMessage, 0, (void *)HandleSmaMessage, 0, (void *)PclassinfoSma, 0, 0};

// data-ok: retail's bytes at 0X2D97A8
void *g_vtableSm[116] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoSm, 0, (void *)InitSm, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetLoParent, 0, (void *)AddLoHierarchy, 0, (void *)RemoveLoHierarchy, 0, (void *)UpdateLoRoot, 0, (void *)CSm_LoadFromBrx, 0, (void *)PostSmLoad, 0, (void *)UpdateLo, 0, (void *)func_001A5E80, 0, (void *)func_0022FBD8, 0, (void *)func_001A5ED8, 0, (void *)func_001A5EE0, 0, (void *)func_001A6E80, 0, (void *)RemoveAloHierarchy, 0, (void *)AddLoGrfEntry, 0, (void *)func_00210330, 0, (void *)LO_SetCloneId, 0, (void *)SetLoGrfzonFromLo, 0, (void *)func_001CB5C8, 0, (void *)CReturnZeroLo, 0, (void *)func_001A6110, 0, (void *)func_001A6118, 0, (void *)LO_PmatWorld, 0, (void *)PxfLoIdentity, 0, (void *)VecLoVelocity, 0, (void *)VecLoAngularVelocity, 0, (void *)func_001A6130, 0, (void *)func_001A6148, 0, (void *)bevy_world_loads_b5_apply_xform, 0, (void *)SetLoPosMatFromLo, 0, (void *)SetLoPosMatFromXf, 0, (void *)CloneLoVirtual, 0, (void *)CLo_Clone, 0, (void *)SetLoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)LO_SetGrfzon, 0, (void *)SetLoGrfField, 0, (void *)ClearLoGrfField, 0, 0, 0, 0, 0, (void *)PartHandle_AddRef, 0, (void *)Sm_Release, 0, (void *)PostScriptMessage, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)func_00114350, 0, 0};

// data-ok: retail's bytes at 0X2D9978
void *g_vtableSo[154] = {0, 0, 0, (void *)OnLoAdd__FP2LO, 0, (void *)func_00132B08, 0, (void *)HandleLoSpliceEvent, 0, (void *)PostLoMessage, 0, (void *)HandleLoMessage, 0, (void *)PclassinfoSo, 0, (void *)InitSo, 0, (void *)AddLo, 0, (void *)RemoveLo, 0, (void *)SetSoParent, 0, (void *)AddSoLoHierarchy, 0, (void *)RemoveSoLoHierarchy, 0, (void *)UpdateSoRoot, 0, (void *)CSo_LoadFromBrx, 0, (void *)PostSoLoad, 0, (void *)UpdateSo, 0, (void *)ProjectSoTransform, 0, (void *)UpdateAloXfWorldHierarchy, 0, (void *)RenderSoSelf, 0, (void *)RenderSoAll, 0, (void *)SetSoRender, 0, (void *)RemoveSoHierarchy, 0, (void *)AddSoHierarchy, 0, (void *)func_00210330, 0, (void *)ALO_SetCloneId, 0, (void *)SO_OnPoolClaim, 0, (void *)SO_OnPoolRelease, 0, (void *)CReturnZeroLo, 0, (void *)TranslateSoToPos, 0, (void *)RotateSoToMat, 0, (void *)PmatWorldSo, 0, (void *)func_001F3FB0, 0, (void *)GetSoVelocityVec, 0, (void *)GetSoAngularVelocityVec, 0, (void *)SetSoVelocityVec, 0, (void *)SetSoAngularVelocityVec, 0, (void *)TransformSoByMatrix, 0, (void *)MatchSoOtherObject, 0, (void *)MatchSoXfMotion, 0, (void *)CloneAloHierarchy, 0, (void *)CSo_Clone, 0, (void *)SetSoRadius, 0, (void *)FReturnFalseLo, 0, (void *)func_001A6EF0, 0, (void *)func_001A6EF8, 0, (void *)SetAloGrfzon, 0, (void *)SetSoGrfField, 0, (void *)ClearSoGrfField, 0, (void *)UpdateSoBounds, 0, (void *)GetSoCpdefi, 0, (void *)PxfFromAloRef, 0, (void *)RemapSoXfRef, 0, (void *)PoxaAllocSo, 0, (void *)func_001F5988, 0, (void *)AdjustSoNewXp, 0, (void *)func_001F4FB8, 0, (void *)func_001F4FC0, 0, (void *)QueueSoContactCallback, 0, (void *)func_001F4FA8, 0, (void *)func_001F5990, 0, (void *)FIgnoreSoIntersection, 0, (void *)FIsSoLocked, 0, (void *)func_001F5998, 0, (void *)InitSoPhysDefaults, 0, (void *)bevy_physics_driver_1f9e70, 0, (void *)ApplySoPendingVelocity, 0, (void *)ApplySoPendingDisplacement, 0, (void *)AdjustSoXpVelocity, 0, (void *)GetSoVelocityAtPos, 0, (void *)AddSoGravityAcceleration, 0, (void *)func_002297F0, 0, (void *)AddSoWaterAcceleration, 0, (void *)FPointInAloParts, 0, (void *)AbsorbSoContactWkrs, 0, (void *)FAbsorbSoWkr, 0, 0};
