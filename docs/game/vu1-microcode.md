# VU1 microcode

The executable carries VU1 microcode in `.vutext` (address `0x259df0`, `0x8540` bytes, 4,264 micro instructions of 8 bytes) and
in 23 `.DVP.overlay.*` sections (`0x800`-byte chunks outside the loaded segments, listed by `.DVP.ovlytab`). It has no DWARF,
`.mdebug` or line information, so names come from the code that uploads and starts the programs.

`scripts/vu/vudis.py <executable>` disassembles all of it (upper and lower word, I/E/M/D/T flags, `loi` constants, branch labels).
`scripts/vu/vuasm.py` assembles that text again and proves it rebuilds every byte (`vuasm.py verify`; `make elf` runs it): an instruction whose
text leaves out a field is kept as raw words, 21 of 4,264 in `.vutext` (the VIF codes between and around the programs) and none in the overlays. `scripts/vu/find_uploads.py` lists where the game code refers into `.vutext`. Instruction indices below are byte offset / 8.

Programs with source in `src/vu/`, written by hand with names and comments (the syntax is in `vuasm.py`'s docstring). `vuasm.py check
<executable>` (`make elf` and `tests/test_vu.py` run it) assembles each one and compares it with the image the executable uploads:

| Source | Instructions | Section |
| :--- | ---: | :--- |
| `src/vu/movie.vsm` | 280 | [The movie program](#the-movie-program) |
| `src/vu/outline.vsm` | 292 | [The outline program](#the-outline-program) |
| `src/vu/blip.vsm` | 472 | [The blip program](#the-blip-program) |
| `src/vu/shadow.vsm` | 972 | [The shadow volume program](#the-shadow-volume-program) |
| `src/vu/renderer.vsm` | 1,932 | [The main renderer](#the-main-renderer) |

## What the disassembly shows

- About half of `.vutext` is zero padding. Real code is matrix products (`mulax`, `madday`, `maddaz`, `maddw`), `clipw`,
  `itof`/`ftoi`, `mulq`, 56 `div`, 21 `mfp` and 34 `xgkick`.
- Four words decode as neither (`0x14000000`, `0x70000000` pairs at instruction 86, 88, 2128, 2130): the `MSCAL 0` code and the DMA `end` tag
  that close the two chains sent once at startup.
- Programs end with an E-bit instruction plus one delay-slot instruction; `vudis.py` splits on that. Many small programs
  (4 to 100 instructions) sit between the big ones.

## Programs and entry points

The game swaps VU1 programs in as overlays: each program is uploaded with VIF `MPG` packets in chunks of at most 256 micro
instructions (2 KB) to VU1 addresses `0x0`, `0x800`, `0x1000`, ... and started with `MSCAL` (VIF code `0x14`, operand = byte address / 8).
The `.DVP.overlay.*` ELF sections are zero-filled placeholders of those chunks (their names carry the chunk's VU1 offset); the code is
in `.vutext`, where chunks of one program sit one instruction apart (pitch 257): the 8 bytes between them, and before the first, are a VIF
`NOP` and the next chunk's `MPG` code. A program's `.vutext` range therefore counts one more than its instructions for every chunk after the first. A 14,000-frame run of an emulator with a log of every VU1
upload and start (`scripts/vu/place_programs.py` reads the log) shows 21 distinct chunks, every one equal word
for word to a `.vutext` slice, and 6.8 million starts of the busiest program. Indices are `.vutext` micro instruction numbers.

| Program | `.vutext` | VU1 range | Uploaded | Code that uploads it |
| :--- | :--- | :--- | ---: | :--- |
| VU0 program (84 instructions) | 2 to 85 | VU0 `0x0` | 1 | `StartupVu0` |
| 2 instructions | 2 to 3 | `0x0` | 1 | |
| Blip, 472 instructions | 91 to 563 | `0x0` to `0xebf` | 9,404 | `EnsureBlipVu1Code` |
| movie program, 280 instructions | 567 to 847 | `0x0` to `0x8bf` | 13,564 | `func_00211A80` |
| 292 instructions | 851 to 1143 | `0x0` to `0x91f` | 16,173 | `EnsureVu1ProgramC` |
| 972 instructions, 4 chunks | 1147 to 2121 | `0x0` to `0x1e5f` | 27,128 | `AddFrameCopyPacket` |
| relight lights | 2133 to 2318 | `0x0` to `0x5cf` | 2 | `UploadRelightLights` |
| main renderer, 1,932 instructions, 8 chunks | 2323 to 4261 | `0x0` to `0x3c5f` | 92,739 | `FinalizeFrameVifs`, `BeginVu1ProgramA` |

Entry points seen (`MSCAL` byte address, `.vutext` index, number of starts):

- 91 to 563: `0x0000` (91, 10,739), `0x0870` (362, 24,148).
- 567 to 847: `0x0000` (567), `0x0030` (573), `0x0060` (579), `0x0090` (585), `0x00c0` (591, 54,306), `0x0100` (599, 40,742), `0x0140` (607, 733,560), `0x0650` (769, 6,055); about 13,589 starts each for the first four.
- 851 to 1143: `0x0000` (851), `0x0738` (1082), `0x07f0` (1105), each 362,803 starts.
- 1147 to 2121: `0x0000` (1147), `0x1910` (1952), `0x1a68` (1995), 718,230 starts each; `0x1aa0` (2002) and `0x1c48` (2055), 27,128 each.
- 2133 to 2318: `0x0010` (2135), 10,978 starts.
- 2323 to 4261, the main renderer: `0x0000` (2323, 6,840,149), `0x2e20` (3804, 3,785,107), `0x2e68` (3813, 868,877), `0x2eb0` (3822,
  954,169), `0x2ee8` (3829, 5,608,153), `0x2ef8` (3831, 434,309), `0x2f80` (3848, 157,044), `0x2fc8` (3857, 349,342), `0x3358` (3972,
  940,695), `0x3628` (4062, 212,254), `0x37a8` (4110, 212,254), `0x3ab0` (4208, 79,047).

In three programs `0x0` does nothing but swap the two buffers; the main renderer's busiest entries after it are the ones for
plain globs, `0x2e20` to `0x2ee8`. `AddBlotMaskPass` builds its `MSCAL` words inline as `(byte address) >> 3 | 0x14000000`
with the operands 0, 6, 12, 18, 24 and 32 (instructions), entries of the movie program.

## The movie program

`src/vu/movie.vsm` draws the 2D movies: the shapes, glyphs and bitmaps of the blots, menus and text. US and PAL hold the same bytes.
Addresses in VU1 data memory are in quadwords; TOP is the buffer of the current batch.

**Setup.** `func_00211A80` uploads the program (`.vutext` bytes `0x11b0` to `0x1a80`), sends the constants with BASE 0, sets BASE 50 and
OFFSET 487 (so TOP is 50 or 537), and starts `0x0c0` and `0x100`. `func_00211C10` starts `0x0c0` once more when the pass ends.

| Entry | Name | Started by | Kicks |
| :--- | :--- | :--- | :--- |
| `0x000` | `kickMaskBeginState` | `AddBlotMaskPass` 1 | the packet at 25: color kept, every test passes |
| `0x030` | `kickMaskEndState` | `AddBlotMaskPass` 2 | the packet at 28: the same, alpha bit set (FBA), depth not written |
| `0x060` | `kickMaskedDrawState` | `AddBlotMaskPass` 3 | the packet at 32: normal blending where the alpha bit is clear |
| `0x090` | `kickNormalDrawState` | `AddBlotMaskPass` 4 | the packet at 35: normal blending and depth test |
| `0x0c0` | `kickAlphaWritten` | `func_00211A80`, `func_00211C10`, `AddBlotMaskPass` 1, 2 | the packet at 21, with FRAME's low word from 11 |
| `0x100` | `kickAlphaKept` | `func_00211A80`, `AddBlotMaskPass` 3, 4 | the packet at 23, with FRAME's low word from 11 |
| `0x140` | `drawShapeBatch` | the packet of a shape (`LoadMovieCharacter`) | the batch's primitives, or an empty packet |
| `0x650` | `drawBitmap` | the packet of a bitmap or window (`LoadMovieCharacter`) | the textured rectangle |

**Constants** (`func_00211528` builds the packets):

| Address | Holds |
| :--- | :--- |
| 11.x | the FRAME word of the buffer being drawn (`VIFBUF`, `src/gs/BlendDisplayOnBufferMismatch_file.cpp`) |
| 13 | the GIF tag of the vertices (XYZ2) |
| 14 to 19 | the tags that set PRIM: strip, fan and line strip, each blended, then antialiased |
| 20.w | written by the program: the vertices the shape may still draw |
| 21 to 38 | the six packets of the table above |

**A draw's input**, from TOP. `DrawMovieShapeCharacter`, `DrawMovieBitmapCharacter` and `EmitGlyphDma` send the first seven quadwords:

| Address | Holds |
| :--- | :--- |
| 0 to 3 | the 2D transform: x axis, y axis, origin (786432.0 added, so that the float's low 16 bits are 12.4 fixed point), a row not used |
| 4 | `SHAPEPARAM`: x antialiases opaque lines, y more batches follow, z depth, w the vertex budget (0: go on with 20.w; `0x7fff`: no limit) |
| 5, 6 | the color added and the color multiplied by |
| 7 | shape: x the number of primitives. Bitmap: its GIF packet starts here, 13 quadwords, or 16 for a window |
| 8 on | shape: for each primitive a header (x kind: 2 strip, 1 fan, else lines; y vertex count; z layer) and a color, then all the vertices |

**Output.** One GIF packet at TOP + 196, kicked over PATH1. A shape's has, for each primitive, a tag with PRIM and the color, then a tag
with the vertices. The program also writes 20.w, clears TOP + 4's y and w (an unlimited w stays) and, for the first of several batches,
copies the seven quadwords to the other buffer. No register carries a value from one start to the next.

A budget that ends inside a primitive drops the whole primitive; one that is used up exactly makes the next primitive's loop run away
([suspected-original-bugs.md](../suspected-original-bugs.md)).

## The outline program

`src/vu/outline.vsm` draws a line along each silhouette edge of a glob: the ink outline. US and PAL hold the same bytes.
`EnsureVu1ProgramC` uploads it (`.vutext` bytes `0x1a90` to `0x23c0`); a packet that `LoadGlobSkinnedFromBrx` builds starts all three entries
for each batch.

| Entry | Name | Does |
| :--- | :--- | :--- |
| `0x000` | `doNothing` | swaps the two buffers, so that the next entry finds the batch in the other one |
| `0x738` | `prepareBatch` | sets up the matrices and the color, or copies them from the batch before, and kicks the state packet |
| `0x7f0` | `drawBatch` | skins and projects the vertices, then draws the silhouette edges |

**Constants**, at absolute addresses, the same as the main renderer's: 0 and 1 screen scale and offset, 2 to 5 the camera's clip matrix,
13.w a break request.

**A batch's input**, from the start of its buffer:

| Address | Holds |
| :--- | :--- |
| 0 to 3 | the glob's matrix |
| 8 | y the outline's strength, z how far it turns red |
| 10 | x flags (1 first batch, 2 second), y the first address after the bones, z the vertices' weights (0: none) |
| 11 | x, y the vertices' start and end; z, w the edges' |
| 12 | the addresses of the four bones' matrices |
| 13 to 17 | the GIF packet of the state: blending and the lines' color |
| 18, 26 | two line packets, used in turn |

An edge record holds the numbers of four vertices, counted from the first: the edge's two and the far corner of each of its two faces. An edge is on the
silhouette when one face turns towards the camera and the other away.

**Output.** The state packet once for each batch, then a GIF packet for each silhouette edge: the same line twice, antialiased with the depth
kept, then plain with only the depth written. Between `prepareBatch` and `drawBatch`, vi4 keeps the batch's address.

## The blip program

`src/vu/blip.vsm` draws the particles of a blip group (`BLIPG`) as textured sprites. US and PAL hold the same bytes. `EnsureBlipVu1Code`
uploads it (`.vutext` bytes `0x2d0` to `0x11a0`); `DrawBlipg` (`src/blip-light/blip_light_13a1e8.cpp`) sends the batches and starts the entry of the
group's kind of sprite, `BLIPG::blipok`. Each entry is a whole program.

| Entry | Name | `blipok` | Draws |
| :--- | :--- | ---: | :--- |
| `0x000` | `drawPlainSprites` | 0 | rectangles that face the camera |
| `0x390` | `drawStretchedSprites` | 1 | rectangles drawn out along the particle's velocity |
| `0x870` | `drawSpinningSprites` | 2 | rectangles that face the camera, turned by an angle |

**Constants**, at absolute addresses: 0 and 1 screen scale and offset, 2 to 5 the camera's clip matrix.

**A batch's input**, from TOP. Rows 1 to 6, 15 on and the colors are the group's constants (`func_0013A688`), sent to both buffers:

| Address | Holds |
| :--- | :--- |
| 0 | x the first particle, y the end, z how many |
| 1 to 4 | four curves of a particle's age, x + y * age + z * age^2: opacity, size, texture frame, weight of the second color |
| 5 | x, y half a sprite's extent for size 1, z the stretch, w the time now |
| 6 | x flags (1: two colors), z the number of textures (a power of two), w the frame's time step |
| 7 to 10 | the group's matrix |
| 15 on | the textures, one GS register write each |
| 47 down | the colors: number n is at 47 - n |
| 48 | the GIF packet, 4 quadwords, then the particles at 52, 10 quadwords each |

A particle comes in with its velocity at +1 (stretched sprites only), then color number, first texture and angle at +2, and its position
and time of birth at +3.

**Output.** One GIF packet at TOP + 48. Each particle's ten quadwords become a texture register write, a color and the four corners of a strip,
over the input. A particle with a corner outside the range the GS can draw keeps its place with drawing off. No register carries a value from one start to the next.

## The shadow volume program

`src/vu/shadow.vsm` draws the volumes that count shadows into the frame buffer's green, and replays the full-screen copies that go with
them. `AddFrameCopyPacket` uploads it (`.vutext` bytes `0x23d0` to `0x4250`). US and PAL differ in one number, `VIEW_SCALE_Y`.

| Entry | Name | Started by | Does |
| :--- | :--- | :--- | :--- |
| `0x0000` | `doNothing` | `LoadGlobStreamedFromBrx`, `LoadGlobIndexedFromBrx`, for each batch, then the next two | swaps the two buffers |
| `0x1910` | `prepareVolume` | | builds the volume, moves it to the screen, kicks its state |
| `0x1a68` | `drawVolume` | | draws the triangles that need clipping, then the strip |
| `0x1aa0` | `replayFrameCopy` | `AddFrameCopyPacket` | patches FRAME and TEX0 words into a packet and kicks it |
| `0x1c48` | `replayTexturedFrameCopy` | `AddFrameCopyPacketTextured` | the same |

**Constants**, at absolute addresses: 0 and 1 screen scale and offset, 2 to 5 the camera's clip matrix, 11 and 12 the eight words a frame copy
can patch in, 13.w a break request. 13.xyz and 14 to 49 are the clipper's work area.

**A batch's input**, from the start of its buffer:

| Address | Holds |
| :--- | :--- |
| 0 to 3 | the glob's matrix |
| 10 | x flags (1 first batch, 2 second, 4 skinned, 8 the only one, `0x400` drawn along the world's axes), y the first address after the bones, z how many vertices the volume has |
| 11 | x, y the caster's vertices, start and end; z, w its edges (none: the volume comes ready made) |
| 12 | x, y the volume's vertices, start and end; z the GS state part, w the one for a volume the near plane cuts |
| 13 | the addresses of the four bones' matrices |
| 14 to 18 | the light, `SHADOWBLOCK` of `BuildObjectLightPacket`: its matrix, x the camera may be in the volume, y the caster's depth, 1 for the far end |

A frame copy's input is a list of patches at 27 (which word, where) and the packet at 35.

**The volume.** Each silhouette edge, seen from the light, adds six vertices to one strip: a triangle to a point on the light's axis at the
caster's depth, the two of the side, and a triangle to the far tip. Every triangle is drawn as a color: green + 2 where it faces the camera,
- 2 where it faces away.

**Output.** The state packet, a GIF packet for each clipped triangle, and the strip; both a second time with the second state when the near
plane cuts the volume. A batch's results (the projected vertices, 10.w and 18.x) stay in its buffer between `prepareVolume` and `drawVolume`; the
next batch copies the matrices, the light and the bones from there.

## The main renderer

`src/vu/renderer.vsm` transforms, lights, skins, clips and draws the globs. `FinalizeFrameVifs` and `BeginVu1ProgramA` upload it (`.vutext` bytes
`0x4890` to `0x8530`). US and PAL differ in one number, `VIEW_SCALE_Y`.

A batch holds up to two meshes, each one triangle strip with a shader of up to three parts (`FillShaders`); the strip is drawn once with each
part's GS state. The packets of `LoadGlobFromBrx` (`CallSubmeshMicrocode`, `CallGlobMicrocode`) start `doNothing`, an entry for the first mesh and one
for the second. "Plain" entries are for a glob that is neither lit, skinned, displaced, faded nor animated.

| Entry | Name | Started for |
| :--- | :--- | :--- |
| `0x0000` | `doNothing` | every batch: swaps the two buffers |
| `0x2e20` | `firstBatchPlain` | the first mesh of a glob's first batch: computes the clip matrix |
| `0x2e68` | `secondBatchPlain` | of its second: copies the shared part from the first |
| `0x2eb0` | `laterBatchPlain` | of a later one: its buffer has the shared part already |
| `0x2ee8` | `secondMeshPlain` | the second mesh |
| `0x2ef8`, `0x2f80`, `0x2fc8` | `firstBatch`, `secondBatch`, `laterBatch` | the same three, with work on the vertices of both meshes first |
| `0x3358` | `secondMesh` | the second mesh; of a lit glob, both |
| `0x3628`, `0x37a8` | `volumeFirstMesh`, `volumeSecondMesh` | the two meshes of a volume of light (shader kind 3), with a cap where the near plane cuts it |
| `0x3ab0` | `finishPending` | `BeginVu1ProgramB`: draws what the last batches left |

**Continuations.** A batch does not wait for the GIF to read its last strip: it leaves the instruction index of what is still to draw in 10.x of
its buffer, and the next batch calls it (`runContinuation`) between two halves of its own work. This is why the vertices are transformed in two
halves.

**Constants**, at absolute addresses (`FlushRenderRecords`, `DrawPassSetupCamera`):

| Address | Holds |
| :--- | :--- |
| 0, 1 | screen scale and offset |
| 2 to 5 | the camera's clip matrix |
| 6 to 9 | the camera's own matrix: 6 where it looks, 9 its position |
| 10 | the ambient light |
| 11.x | the FRAME word |
| 13.w | a break request; x to z and 14 to 49 are the clipper's work area |

**A batch's input**, from the start of its buffer. `RenderGlobset` sends 0 to 3, 8, the lights, the bones and the displacement matrices, the glob's packet the rest (`BATCHDESC`,
`SUBMESHDESC` in `src/new_167320/LoadGlobsetBndTreeFromBrx_file.cpp`):

| Address | Holds |
| :--- | :--- |
| 0 to 3 | the glob's matrix |
| 4 to 7 | the clip matrix, computed by the program |
| 8 | x the glob's alpha, w a texture to use instead of the shader's own |
| 9 | fog (`FGFN`): bias, scale, the distance where it starts |
| 10 | x the continuation, z a triangle needs clipping (both written by the program), w the cap's list of points |
| 11 | x flags (2 lit, `0x10` skinned, `0x20` skinned and lit, `0x40` displaced, `0x80` two-sided, `0x100` to `0x400` turned to the camera or upright; 1 and 4 a volume's first and second batch), y the end of the shared part, z how vertices are displaced, w the bones or the displacement matrices |
| 12 | the addresses of the four bones' matrices |
| 13 to 16 | the first mesh: vertices, middle, end, count; the three parts and the cap's; the source vertices, the chain, the animation, the fade; light added, the fade's normals, weights, texture frames |
| 17 to 20 | the second mesh, the same |
| 21 to 32 | four lights, three quadwords each (`RebuildLight`) |

A vertex is four quadwords: texture coordinates and the link of its chain, two colors, position. Vertices that share a source vertex form a
chain, so that lighting and skinning run once for all of them. A position's w is also the last word of XYZF2: its bits 12 to 15 say whether the
triangle is drawn, hidden, culled or left to the clipper.

**Output.** For each part of each mesh a state packet and the strip, then, with each of the first two parts, a GIF packet for
each triangle that had to be clipped, with the state sent again after it. Between the starts of one batch, vi4 is set anew from TOP; the buffer carries the rest.

Three pieces have no caller: a counting loop at `0x10`, `breakOnRequest`, and a packet that sets the FRAME write mask at `0x3b88` and `0x3b98`.

## Not done

- Source for the relight lights program, the VU0 program and the two small ones.
- A run that compares what the sources' comments say with what the programs do: the bytes are proved, the comments come from reading.
- A run that reaches every program: the trace covers the scripted 14,000 frames only. The two small unit 1 programs and the VU0
  program were each uploaded once or twice.
- Which `MSCNT` continuations exist: none appeared, so every start is an `MSCAL`.
- Whether `0x260052` (one pointer in `.rodata`) is an address or a coincidence: it is not 8-byte aligned.
