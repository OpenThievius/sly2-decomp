# Suspected bugs of the original game (2026-12-28)

Behaviour of retail Sly 2 (USA, `SCUS_973.16`) that looks wrong or surprising in the matched C, and that the source reproduces on
purpose. Read from the US branch of `src/`; PAL was not checked entry by entry.

**Nothing here was tested in the running game.** What the code does is read from source that matches retail. That it is a mistake, and
what a player would see, is our judgement. Names and types are ours, so a wrong type can look like a game bug: entries that rest only on
a doubtful type or declaration are left out.

Confidence says how sure we are that the original code is wrong, not how often it runs:

- **High**: no reading makes the code intended.
- **Medium**: looks wrong, but it may be intended, or it rests on our reading of a field or a caller.
- **Low**: odd, and intent is quite possible.

Do not "fix" any of these in `src/`: it would break the match. A port fixes them under its own switch ([PORTING.md](PORTING.md)). Files
below are relative to `src/`. A new entry needs its function checked against the current source.

## Likely to have an effect in play

### Camera, drawing and interface

| Function | What it does, and why it looks wrong | Likely effect | Confidence |
| :--- | :--- | :--- | :--- |
| `CheckFollowCameraTargetInSight` `0x2236E8`<br>`tn/CheckFollowCameraTargetInSight.cpp` | Builds the box of five points about the focus, but takes the upper corner as the maximum of the *lower* corner and the new point, so it ends as the last point alone. | The search for occluding objects covers too small a box: an object can be missed and the camera counts the focus as visible. | High |
| `ActivateCplook` `0x14FF38`<br>`tn-rip/ActivateCplook.cpp` | When the focus is not a `JT`, offsets the two tilt limits by the current tilt, then overwrites both with the clamped current tilt, so minimum equals maximum. | No vertical look for such a focus. | Medium |
| `BeginFontDraw` `0x15F220`<br>`font/BeginFontDraw.cpp` | The scissor's left edge scales `left` by 0.8; the right edge divides `left` by 640 and scales only the width by 0.8. | A text box's clip rectangle ends about 0.8 x `left` pixels short of its right side. | High |
| `CFont::PushScaling` `0x15F078`<br>`font/PushScaling__5CFontff.cpp` | Saves the x scale as both x and y; `PopFontScale` restores y from it. | After a push and pop the font's vertical scale equals its horizontal one, visible when they differed. | High |
| `UpdateBinocHud` `0x19DA78`<br>`cnvo-steppipe/bevy_player_p15_binoc_default_file.cpp` | Remembers the focus *kind* from one frame to the next, then tests it as if it were the previous focus *mode*. | While the mode is 4 and the kind is not, the label `0x353` is restarted every frame; it can also fail to stop. | Medium |
| VU1 movie program, `drawShapeBatch`<br>`vu/movie.vsm` | Stops at a vertex budget below 0, but not at exactly 0. The next primitive then gets a last vertex before its first, and the loop writes until the 16-bit address wraps. | When a fading shape's budget ends exactly at a primitive's end and more follow, VU1 data memory is overwritten and the kicked packet is garbage. | High |
| VU1 blip program, `drawStretchedSprites`<br>`vu/blip.vsm` | The test for a sprite shorter than it is wide squares the squared length once more, so it compares length^2, not length, with the width. | A sprite under 1 unit long can be made square although it is longer than wide; one over 1 unit can stay shorter than wide. | High |
| VU1 main renderer, `drawVolume`<br>`vu/renderer.vsm` | Clips the second mesh's triangles with the third shader part of the *first* mesh; the strip itself, and every other pass, uses the second's. | In a volume of light with two shaders, those of the second mesh's triangles that need clipping take the first's state. | High |
| `FormatSubtitleGrf` `0x227940`<br>`new_2271f8/new_2271f8_227940.cpp` | For each flag set, `sprintf`s the character to the start of the buffer instead of appending. | Only the last flag's character survives. Harmless if only one flag is ever set. | Low |

### Effects, animation and physics

| Function | What it does, and why it looks wrong | Likely effect | Confidence |
| :--- | :--- | :--- | :--- |
| `MoveEffectsAndBounds` `0x1CDF88`<br>`rip/MoveEffectsAndBounds.cpp` | Subtracts the margin from the greatest corner of the box as from the least one. | With a non-zero margin the bounds shift instead of growing, so effects near the upper side can be culled early. | High |
| `SoHitTurner_Update` `0x1801B8`<br>`new_1800d8/SoHitTurner_Update.cpp` | Multiplies a matrix that nothing has set and passes the result to the object's orientation setter (vtable slot 30). | A turning object of this class gets an orientation built from stack leftovers. | High |
| `GoalAlertStand_PosFindStand` `0x17BFF8`<br>`hide-puffer/GoalAlertStand_PosFindStand.cpp` | The reference point for "closest point on each clipped segment" is never set. | The guard keeps the point closest to a leftover value, not to the intended place. | High |
| `SetAttachSubstate` `0x192BD8`<br>`new_190c58/SetAttachSubstate.cpp` | For attach kind 3, evaluates the curve's tangent and never uses it; normalizes a vector of which only z is set. | Which way the player faces along the curve (`fReverse`) depends on stack contents. | High |
| `RemapSoXfRef` `0x1F4CA0`, `CloneXfmXfRef` `0x231220`<br>`so-po/RemapSoXfRef.cpp`, `alo-lo/InitXfm_file.cpp` | When re-pointing a copied transform, the `ptMax` case assigns `ptMin`. Twice, in two copies of the code. | The copy's `ptMin` points at its maximum and `ptMax` still points into the source object. | High |
| `UpdateRopeSimFree` `0x1E8378`<br>`new_1e7a28/UpdateRopeSimFree.cpp` | In mode 3, stores each middle node's interval length where the running length belongs; the recompute that would correct it is skipped in this mode. The last node gets the running length. | The rope curve's parameter values are wrong between its ends. | Medium |
| `EvaluateAcpbl` `0x138970`<br>`blend/FillBlAmrsg_file.cpp` | For a weighted blend entry with no curve, writes the rest position and zero velocity into the running sums, not into the entry's values, then adds the entry's stale or unset values. | A wrong or jittering position when such an entry takes part in a blend. | High |
| `Swarm_Update` `0x181F60`<br>`pzo-hide/Swarm_Update.cpp` | Integrates the roll spring's velocity into `offset` instead of `roll`. | A rider never rolls from this spring, and its offset drifts by the roll's velocity. | High |

### Guards, AI and paths

| Function | What it does, and why it looks wrong | Likely effect | Confidence |
| :--- | :--- | :--- | :--- |
| `func_00172888` `0x172888`<br>`unsorted/fun_00172888.cpp` | A `qsort` comparator that returns only 1 ("a is less") or 0, never a negative value. It orders the guard's search candidates. | The order depends on the library's `qsort`, so the search spots chosen need not be the intended ones. | High |
| `FAddSearchCand` `0x172798`<br>`new_1715f0/FAddSearchCand.cpp` | Turns a negative relative heading into 2π - angle instead of 2π + angle. | Candidates on one side get the mirrored heading, which also steers the random spots added after them. | High |
| `NCompareHitfxForGuard` `0x20A168`<br>`step-rwm/NCompareHitfxForGuard.cpp` | The second distance test repeats the first with the operands swapped, so "a is farther" never returns 1 and falls through to address order. | Two otherwise equal disturbances are ranked by memory address when the second is nearer. | High |
| `FindPathAStar` `0x1BF980`<br>`path/FindPathAStar__FP2CGP3CGVT1iPiPP3CGV.cpp` | The heuristic measures from the node being expanded, not from the neighbour being queued. The maximum path length argument is never read. | Paths that are not the shortest; no bound on the path written to the caller's buffer. | High |
| `GetJtPipeGoalMat` `0x1C3500`<br>`steppipe/GetJtPipeGoalMat.cpp` | On an open pipe, tests `s` instead of the probed place against the far end. | Probes past the end are not skipped (their samples are clamped). If `s` itself were past the end, the loop would never exit. | High |
| `FFindClosestPointInCg` `0x1C0320`<br>`path/FFindClosestPointInCg.cpp` | Calls `PcgtPointInCgSafe` without its fourth argument, the flags. | Whether faces outside the graph count depends on a leftover register. | Medium |

### Scripts, missions and save data

| Function | What it does, and why it looks wrong | Likely effect | Confidence |
| :--- | :--- | :--- | :--- |
| `bevy_splice_eval_reset` `0x1281B0`<br>`new_127e90/bevy_splice_eval_reset_file.cpp` | The script garbage collector: for a method bound in a frame, marks whatever `node` held before (possibly nothing), not the method. | A live method can be swept, and the generation is written through a stale or null pointer. | High |
| `CFrame_RemoveParent` `0x127B70`<br>`splice-eval-splice-frame/bevy_splice_frame_set_parent_file.cpp` | Passes the frame pointers themselves to the copy, not the addresses of their slots; the destination is the slot just cleared to null. | Removing a parent other than the last leaves a null in the list and copies frame contents to address 0. | High |
| `CompareScriptValues` `0x1205B8`<br>`splice-bif/CompareScriptValues.cpp` | Has no case for floats, vectors or other boxed kinds, and returns the unset result variable. | Script equality of two such values gives an arbitrary answer. | High |
| `HandleWaterMessage` `0x229370`<br>`break-mat/InitBrk_file.cpp` | Reads the list entry's object before testing the entry for null. | A "leave the water" message for an object not in the list reads and posts through a null entry. | High |
| `FSeqnodeRecordDone` `0x1E3890`<br>`stepguard-jsg/AddJsgContext_file.cpp` | Record kind `0x58` uses the object it looked up without a null test, unlike the kinds around it. | A crash or wrong result if the mission names a missing object. | Medium |
| the same | Waiting for a button on a given character: with no controller on that character, the record counts as done. | The step is skipped. May be a deliberate fallback. | Low |
| `func_00104558` `0x104558`<br>`new_100008/fun_00104558.cpp` | A script binding reads four numbers from its arguments and passes them to a callee that takes none of them. | The script's values have no effect. May be a removed feature. | Low |
| `UpdateVolbtn` `0x149440`<br>`alarm-button/FAbsorbButtonWkr_file.cpp` | Sorts the array of all candidates instead of the array of objects inside, which it then compares with last frame's. | The "who is inside changed" event (9) can fire when only the order changed. | High |
| `RemoveGuardIgnoredClass` `0x208948`, `RemoveGuardClassFilter` `0x208A90`, `RemoveGuardPriorityClass` `0x208728`<br>`step-rwm/` | Advance the index after shifting the list down, skipping the entry that moved. The matching `Add` functions accept duplicates. | Of two adjacent copies of a class, one survives removal. | Medium |
| `FAddRsmg` `0x20FEC0`<br>`button/FAddRsmg__FP4RSMGiPii3OIDN24.cpp` | Refuses to add when `count + 1 >= max`. | The last slot is never used: callers pass 4 and get 3 records. | Medium |

## Latent: needs data or a state that may never occur

No check was made that shipped levels reach any of these.

### Buffers that can be overrun

| Function | What can happen | Confidence |
| :--- | :--- | :--- |
| `AddStgSwitchStage` `0x1BB950` (`mpeg-memcard/AddStgSwitchStage.cpp`) | Accepts 32 stages, but `LoadStgSwitchFromBrx` allocates 32 nodes and starts the list at the second: the 32nd stage is one past the end. | High |
| `BuildCrvExcludedRanges` `0x1E9C88` (`new_1e7a28/RemeasureRopeSim_file.cpp`) | Collects up to 64 ranges and copies all into an array of 16. | High |
| `Spire_AddEdgePlanes` `0x1856C0`, `PosPushOutOfPlanes` `0x185A80` (`new_184f98/`) | The first appends planes with no bound to a list of 8; the second sizes its work arrays for 6. | High |
| `Obstacle_SetConvexHull` `0x1BDBF0`, `MergeObstacles` `0x1BDE80` (`mpeg-memcard/Obstacle_Init_file.cpp`) | The hull is built in 128 points, and the merge passes the total point count of all obstacles unchecked. The sort under it also compares x only. | Medium |
| `ClsgMergeAlsg` `0x14C9F8` (`clip/ClsgMergeAlsg.cpp`) | Tests for overflow after writing: one segment can be written past the scratch buffer. | High |
| `CobstacleFindPathzoneBox` `0x1C1700` (`new_1c0920/LoadSwPzgraphFromBrx_file.cpp`) | Can store `max + 1` entries, while callers size their arrays to `max`. | High |
| `CposFindPath` `0x1BFF28` (`path/CposFindPath__FP2CGP6VECTORT1iT1.cpp`) | When both ends lie in one face, writes 3 points whatever the caller's maximum. | High |
| `ShopMenu_BuildList` `0x1DBD10` (`game-stepguard/ShopMenu_BuildList.cpp`) | The bound allows 65 rows in 64. The current table sizes cannot reach it. | High |

### Values left unset or lookups that fail

| Function | What can happen | Confidence |
| :--- | :--- | :--- |
| VU1 main renderer, `displaceVertices` (`vu/renderer.vsm`) | Moving the texture coordinates stores z too, which it never loaded, over the link of the vertex's chain. Lighting or fading the same glob afterwards would follow the wrong links. | Medium |
| VU1 main renderer and shadow volume program, `clipTriangle` (`vu/renderer.vsm`, `vu/shadow.vsm`) | After the near plane has cut a triangle, the test for the far plane reads the clip flags before those of the last corners are ready. A triangle that crosses both planes can keep a part past the far one. | Medium |
| VU1 main renderer, `drawVolume` (`vu/renderer.vsm`) | Scales the color of the third shader part once for each mesh. The loader gives meshes with the same shader one copy of the part, so its alpha takes the glob's alpha twice. | Medium |
| `CposFindPath` `0x1BFF28` (as above) | When the search finds no path, returns 2 points instead of 0, the first never written. | Medium |
| `GrowPathzoneSlots` `0x1C1D20` (`new_1c0920/LoadSwPzgraphFromBrx_file.cpp`) | The new slot count is unset for a pathzone that already has 128 slots. | High |
| `RemovePathzoneEndpoints` `0x1C18B8`, `RemovePathzoneObstacle` `0x1C1968` (same file) | An obstacle not in the pathzone writes one past the slots and moves endpoints by unset indices. | High |
| `ImrsgLookUp` `0x138370` (`blend/FillBlAmrsg_file.cpp`) | With no match, returns the count and leaves the time unset; callers index with the result. | Medium |
| `CalculateBlendAmrsg` `0x1380F0` (same file) | With every weight 0, the blend start is never set. | High |
| `FindClosestScriptCmd` `0x170E90` (`jsg-jt/FindClosestScriptCmd.cpp`) | With no qualifying command, returns an unset record. | High |
| `BindTextBinocReadout` `0x210FE0` (`po-screen/BindTextBinocReadout.cpp`) | The zoom is unset when the binocular phase is neither 0 nor 1. | High |
| `func_001430C8` `0x1430C8` (`new_13f888/fun_001430c8.cpp`) | With no look target and look kind 1 or 2, the quadrant is unset. | Medium |
| `SetSoImpactKind` `0x1F7A68` (`so-sm/so_sm_1f77c0.cpp`) | For an impact kind outside 0 to 3, the flags and damage written to the shapes are unset. | Medium |
| `ChooseSpawnPosition` `0x15A808` (`dzg-emitter/InitEmitb_file.cpp`) | A mesh emitter with no faces uses an unset face pointer. | High |
| `SetAcrblAxisXfSegment` `0x12C768` (`new_12ae28/SetAcrblAxisXfSegment.cpp`), and `bevy_anim_keys_axis_segment` | With no keys, the key index is unset but still used for any axis that has a table. | Medium |
| `DrawFade` `0x15DD48` (`emitter-font/InitFade_file.cpp`) | At or past the end of all three legs, the colours and divisor are unset; `UpdateFade` normally removes the fade first. | Medium |
| `SpawnSwHitFx` `0x156B98` (`new_1569b8/SpawnSwHitFx_file.cpp`) | A kind other than 0 or 1 spawns from an unset definition. | Medium |
| `PgoalConstruct` `0x1EF138` (`shdanim-sm/GoalStack_Init_file.cpp`) | An unknown goal kind returns the unset third argument. | Medium |
| `UpdateDysh` `0x225300` (`new_225300/UpdateDysh.cpp`) | Takes the position of `ploPos` with no null fallback, unlike its two other uses. | Medium |
| `UpdateJtSafePoints` `0x19FC30` (`jp-stepzap/AddSafePointOnMember_file.cpp`) | Tests the member pointer for null after reading through it. | High |

## Minor: wrong or wasted code with little or no effect

| Function | What it does | Confidence |
| :--- | :--- | :--- |
| `JobMenu_BuildList` `0x1DCED8` (`game-stepguard/JobMenu_BuildList.cpp`) | Clears the rows with a `memset` of 0 bytes; the count is reset anyway. | High |
| `LoadMemoryCardSaveSlots` `0x1ABA10` (`memcard/LoadMemoryCardSaveSlots.cpp`) | Drops each `ReadSaveSlot` result, so the loop's error test never changes and the slots count as read. An empty slot also returns an error, so using it unchanged would be wrong too. | Low |
| `ReadbackRelitColors` `0x167E58` (`new_167320/LoadGlobsetBndTreeFromBrx_file.cpp`) | Packs the second row of pixels with the first row's alpha bit. | Low |
