# WebGPU renderer: replacing the Vulkan/MoltenVK GPU layer

Owner decision (2026-12-12): drop ReXGlue's Vulkan GPU plugin (and MoltenVK) and write a
WebGPU back-end, using xenia-edge's Metal back-end as the reference, since Xenia-edge on
the owner's M4 Mac renders Top Spin 4 matches correctly.

## Why

Measured on the Mac, `build-o2`, scripted boot to an exhibition match (`nav_match.txt`):

| Run | Path | Result |
|---|---|---|
| diag1 | Vulkan `fsi` (MoltenVK) | Menus and UI correct. All 3D (court, players, stands) is garbage: fine vertical stripes plus shifted copies of earlier frames. HUD on top is correct. |
| diag2 | Vulkan `rtv` (MoltenVK) | Black from swap ~1441 (Swing takes over) onward, menus included. |
| diag3 | `rtv`, `--async_shader_compilation=false` | Inconclusive: 320 swaps in 141 s with a cold cache. |
| Xenia-edge 2.0.1, `gpu = "metal"`, `render_target_path = "performance"` | host render targets | Owner reports: match looks perfect. |

Note that the working Xenia setup uses host render targets, with no fragment-shader
interlock. That is the only model WebGPU can do, so the approach is proven for this game.

## Reference

- `has207/xenia-edge` @ `2307bf73154da0819ccbc4e54b83ce1e6a9e48fc` (BSD-3, Ben Vanik et al.).
- Metal back-end: `src/xenia/gpu/metal/`, about 21k lines. The biggest files are:
  - `metal_command_processor.cc` (7.3k)
  - `metal_render_target_cache.cc` (6.6k)
  - `metal_texture_cache.cc` (3.5k)
- Shared code it sits on: `render_target_cache`, `texture_cache`, `primitive_processor`,
  `shared_memory` and the SPIR-V shader translator, about 25k lines together.
- What does not carry over: its main shader path is SPIR-V -> DXIL -> Apple Metal Shader
  Converter (proprietary). WebGPU instead uses SPIR-V (the same translator ReXGlue has) ->
  WGSL via Tint.

## Design

New GPU plugin, `rexgpu-webgpu`, written against Dawn's `webgpu.h`. The same source builds:

- natively on macOS against Dawn, which runs on Metal (the development loop: fast builds, real
  debugger);
- for the browser with Emscripten `--use-port=emdawnwebgpu` (Chrome's WebGPU).

Mapping from Xenos concepts to WebGPU:

| Xenos | WebGPU |
|---|---|
| Guest physical memory (512 MB) | One storage buffer for shared memory, with uploads on page-watch, as in xenia-edge `metal_shared_memory` |
| EDRAM | Host render targets ("performance" path); ownership transfers and resolves done as draws and compute passes, following `metal_render_target_cache` |
| Resolves (EDRAM -> memory) | Compute pass writing the shared-memory buffer |
| Textures | Untile and convert in compute into WebGPU textures, following `metal_texture_cache` |
| Primitive types with no host equivalent (rect lists, quads, point sprites) | Index or vertex expansion in compute. Metal has no geometry shaders either, so edge's fallbacks apply directly |
| Shaders (ucode) | Rex SPIR-V translator -> Tint -> WGSL. The game's finite shader set is cached offline into the asset pack |
| Gamma / PWL ramps | Fragment pass at present |

WebGPU limits to design around:

- no geometry shaders;
- no fragment-shader interlock;
- no 64-bit atomics;
- storage-texture format limits;
- 8 storage buffers per stage by default;
- `maxBufferSize` of at least 256 MB by default, so the 512 MB shared memory is split in two
  or bound as two ranges.

## Steps

1. Build Dawn plus Tint natively on the Mac. Write the plugin skeleton: device, surface, and
   presenting the guest front buffer (blank -> logo).
2. Shared memory, then textures, then 2D draws: logos and menus correct, compared against the diag1 menu frames.
3. Host render targets plus resolves: 3D in the practice court and in a match, compared
   against Xenia captures.
4. Primitive expansion, MSAA, depth formats, gamma.
5. Same code under Emscripten in Chrome: frame rate, then a pipeline/shader cache in the asset
   pack.
6. Delete the Vulkan plugin and MoltenVK from the build.
