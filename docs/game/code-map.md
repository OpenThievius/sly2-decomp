# Code map

A first map for reading the matched code. It covers the main systems, not every folder.

## Reading folder and file names

- A folder under `src/` is a **module**: a run of functions placed against a Sly 1 source file by a matcher. It is a guess
  ([modules-and-units.md](modules-and-units.md), [modules.tsv](../../config/recovered/modules.tsv)). `new_<address>` is a run with no Sly 1 file.
- **Do not trust a folder name.** [jsg/](../../src/jsg) holds matrix maths. [wipe/](../../src/wipe) holds one menu constructor, and the
  screen wipe is in [new_144b58/](../../src/new_144b58). [stepguard-sw/](../../src/stepguard-sw) holds `main`.
- `jt` in a folder name need not mean the player: much of [jt/](../../src/jt) is the guards' scripts.
- A file is either one function, or a whole retail source file (often `*_file.cpp` or `<module>_<address>.cpp`). A whole file is often named
  after just one of its functions: `LoadSwFromBrx` is in [LoadSwStringsFromBrx_file.cpp](../../src/new_13d8b8/LoadSwStringsFromBrx_file.cpp).
- Function names are ours, recovered from evidence. Some mislead: `bevy_camera_follow_activity` is called on the job manager.
  `fun_<address>` and `func_<address>` are not named yet.
- To find a function, search [MANIFEST.tsv](../../src/MANIFEST.tsv) by name or address. Its `layer` column (platform, engine, game) is
  approximate ([layers.py](../../scripts/layers.py)).

## Where the game starts

`main` is in [main.cpp](../../src/stepguard-sw/main.cpp). It runs `StartupAll`, then `StartGameBoot`, then loops for ever.

| Step | What happens | Code |
| :--- | :--- | :--- |
| `StartupAll` | runs a table of startup steps (DMA, IOP, GS, heap, pads, sound, ...) while drawing progress | [stepguard_sw_1a7890.cpp](../../src/stepguard-sw/stepguard_sw_1a7890.cpp), table `D_002BFCE0` in [stepguard-sw.cpp](../../src/data/stepguard-sw.cpp) |
| `StartGameBoot` | sets region and language, starts the boot queue | [StartGameBoot.c](../../src/frm-splice-frame/StartGameBoot.c) |
| Boot queue | a movie, the memory card check, then the first level | [StartBootQueue.cpp](../../src/light-stepguard/StartBootQueue.cpp), [bootq.h](../../include/bootq.h) |

Each pass of the main loop does this, in order:

1. `ExecuteSwLoadRequest`: load a level if one was asked for.
2. Read the pad (`UpdateJoy`), then service the disc (`UpdateCd`), the camera (`func_0014D470`) and the clock.
3. `UpdateSw`: run the world ([new_225aa8_226550.cpp](../../src/new_225aa8/new_225aa8_226550.cpp)). When the clock is stopped it calls `UpdateSwPaused`.
4. `CGc_Update`, then `OpenFrame`, `RenderSw` and `FlushRenderRecords`, the screen wipe, `CloseFrame`.

`CloseFrame` hands the frame to a separate render thread, `FrameRenderLoop` ([frm/](../../src/frm)), which sends it to the hardware.

## Level load

1. `RequestTransition` ([so_wr_22b040.cpp](../../src/so-wr/so_wr_22b040.cpp)) starts a screen wipe, or records the request at once.
2. `SetSwLoadRequest` stores the request in the world.
3. [ExecuteSwLoadRequest.cpp](../../src/new_20e040/ExecuteSwLoadRequest.cpp) opens the level file, shuts the old world down and builds a new one.
4. `LoadSwFromBrx` reads sound, save variables, strings, collision tree, scripts, shaders, path zones and objects.
5. `PloNew` ([PloNew.cpp](../../src/new_13d8b8/PloNew.cpp)) creates each object through its class's factory. The object then loads itself (`LoadFromBrx`).
6. `PostSwLoad` calls each new object's `PostLoad`, and the player is placed at a spawn point.

## The object model

The world, `SW` ([sw.h](../../include/sw.h)), is one global, `g_sw`. It keeps lists of objects by id and by class.
Most things in a level are `LO` objects ([lo.h](../../include/lo.h)). Behaviour is in virtual functions: `Init`, `LoadFromBrx`, `PostLoad`, `Update` and more.

```text
BASIC                      root: script frame, sidebag, subscribers       lo.h
|- SW                      the world                                      sw.h
|- CM                      the camera manager                             cm.h
|- GOAL                    one step of an actor's behaviour               goal.h, goals.h
|- ASEGA                   a playing handle on an animation               asega.h
`- LO                      an object in the world                         lo.h
   `- SO                   solid: transforms, geometry, physics           so.h
      `- PO                playable: controller, camera                   po.h
         `- STEP           walks                                          step.h
            |- JT          the player (Sly, Bentley, Murray)              jt.h, sly.h, bentley.h, murray.h
            `- STEPGUARD   a guard                                        stepguard.h
```

- Each class has an id and a record in a class table: parent, size and factory ([classinfo.h](../../include/classinfo.h),
  [class_diff.tsv](../../config/recovered/class_diff.tsv)). Factories are in [new_100008/](../../src/new_100008).
- `DL` ([dl.h](../../include/dl.h)) is the game's linked list. You will see it everywhere.
- Not everything is an `LO`. Particles (`RIP`, [rip.h](../../include/rip.h)) have their own layout.
- A header comment says how each field was established. `unknown_0x...` is a gap.

## Systems

| System | Main folders under `src/` | Start with |
| :--- | :--- | :--- |
| Player, shared | [new_13f888](../../src/new_13f888), [new_1942f0](../../src/new_1942f0) (jumps, ledges) | [jt.h](../../include/jt.h) |
| Sly, Bentley, Murray | [joy-jt](../../src/joy-jt) (`InitSly`), [bbmark-blend](../../src/bbmark-blend), [mpeg-memcard](../../src/mpeg-memcard) | [sly.h](../../include/sly.h), [bentley.h](../../include/bentley.h), [murray.h](../../include/murray.h) |
| Guards and their goals | [step-rwm](../../src/step-rwm), [rwm-steprun](../../src/rwm-steprun), [hide-puffer](../../src/hide-puffer), [new_17dd70](../../src/new_17dd70), [new_1715f0](../../src/new_1715f0) | [stepguard.h](../../include/stepguard.h), [goals.h](../../include/goals.h) |
| Guard scripts and sequences | [jsg-jt](../../src/jsg-jt), [gs-jsg](../../src/gs-jsg), [jt](../../src/jt), [stepguard-jsg](../../src/stepguard-jsg) | [guardscriptbeh.h](../../include/guardscriptbeh.h), [seqnode.h](../../include/seqnode.h) |
| Splice script language | `splice-*` folders, [new_127e90](../../src/new_127e90), [new_100008](../../src/new_100008) (`RefCall*` bindings) | [cref.h](../../include/cref.h), [splicenodes.h](../../include/splicenodes.h) |
| Jobs and tasks (missions) | [new_161458](../../src/new_161458), [sensor-geom](../../src/sensor-geom) | [job.h](../../include/job.h) |
| Physics and contacts | [new_1f88d8](../../src/new_1f88d8) (`SolveSw`), [sensor-bbmark](../../src/sensor-bbmark), [dl-dzg](../../src/dl-dzg) | [oxa.h](../../include/oxa.h), [dzg.h](../../include/dzg.h), [phys.h](../../include/phys.h) |
| Collision tree and paths | [bsp](../../src/bsp), [clip](../../src/clip), [path](../../src/path), [new_1c0920](../../src/new_1c0920) (path zones) | [bsp.h](../../include/bsp.h), [pathzone.h](../../include/pathzone.h) |
| Camera | [new_14d1d0](../../src/new_14d1d0), [tn](../../src/tn), [tn-rip](../../src/tn-rip) | [cm.h](../../include/cm.h), [cplcy.h](../../include/cplcy.h) |
| Animation | [aseg](../../src/aseg), [aseg-asega](../../src/aseg-asega), [asega](../../src/asega), [blend](../../src/blend) | [asega.h](../../include/asega.h) |
| Rendering | [frm](../../src/frm), [gs](../../src/gs), [dmas](../../src/dmas), [vifs](../../src/vifs), [gifs](../../src/gifs), [new_167320](../../src/new_167320) (models) | [frm.h](../../include/frm.h), [globset.h](../../include/globset.h), [shd.h](../../include/shd.h) |
| Particles and effects | [rip](../../src/rip), [blip](../../src/blip), [dzg-emitter](../../src/dzg-emitter) | [rip.h](../../include/rip.h), [emitter.h](../../include/emitter.h) |
| Menus and HUD | [game-stepguard](../../src/game-stepguard), [smartguard-ac](../../src/smartguard-ac) (pause), [screen-font](../../src/screen-font), [po-screen](../../src/po-screen), [font-break](../../src/font-break) | [menu.h](../../include/menu.h), [blot.h](../../include/blot.h) |
| Sound | [sound](../../src/sound), [new_1fbf20](../../src/new_1fbf20) | [sndsystem.h](../../include/sndsystem.h), [sound-banks.md](sound-banks.md) |
| Save data and memory card | [new_1d7780](../../src/new_1d7780), [memcard](../../src/memcard), [memcard-memory](../../src/memcard-memory) | [savevars.h](../../include/savevars.h), [memcard.h](../../include/memcard.h) |
| Controller | [joy](../../src/joy), [new_1c3df8](../../src/new_1c3df8) (virtual pad) | [joy.h](../../include/joy.h) |
| Sony SDK | [sdk](../../src/sdk) | not game code |

The folders listed for a system are not all of it, and most also hold unrelated functions.

## Elsewhere

- [constructor_list.tsv](../../config/us/constructor_list.tsv): retail's static initialisers, which run before the game proper. It is also the
  evidence for where whole source files end ([whole_files.tsv](../../config/us/whole_files.tsv)).
- [executable-layout.md](executable-layout.md): where code and data sit in the executable.
