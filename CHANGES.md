# Brave Firefighters Recomp — Changes

This project is a modified fork of Pocket_lucho's Planet Harriers Recomp
(Sega Hikaru static recompilation engine), licensed under GPL v2 (see
`LICENSE`). The fork base was the upstream `main` branch as obtained on
2026-12-26 (upstream program version string at the time: 0.2; upstream
release line: Planet Harriers v0.3, 2026-11-30). The exact upstream commit
hash was not recorded at fork time; this file records the base date and the
modifications made for Brave Firefighters.

Brave Firefighters version: 0.1.0-test (2026-12-26, work in progress).

## Modifications for Brave Firefighters (2026-12-26)

- ROM loading table replaced with the Brave Firefighters set
  (`epr-21994`–`epr-21999` program EPROMs, `mpr-22000`–`mpr-22023` data
  mask ROMs); the 315-5881 protection chip is not present on this board and
  its initialization is disabled.
- MIE EEPROM factory data replaced with the Brave Firefighters values
  (game ID `BAK`).
- Planet Harriers-specific idle loops and widescreen hook disabled;
  Brave Firefighters vblank idle loop added.
- Command processor semantics completed/fixed for this game: vertex R/P
  (rotate/translate) header bits, TEXRAM CPU writes, A91/C91 blending word,
  viewport/UV-panning/nocull handling, alpha-threshold table (opcode 154)
  with texel alpha remapping, backface culling for all polytypes, and
  static-vertex position decoding.
- Eurasia even/odd field bits toggle per vblank (fixes model ready/draw
  gating for fire/FX models).
- AICA: DMA length/register-write semantics, conditional ARM yield, and
  AICA RAM initialized to `0xff` (simulating BIOS residue) so the sound
  driver's first bank load is acknowledged.
- MIE single-output command mapping corrected (nozzle vibration outputs).
- New hose input layer (`emu/bff_input.h`): absolute mouse/gamepad aim,
  WATER/FOG/OUT OF SCREEN mapping for 1P/2P, off-picture detection,
  nozzle-vibration rumble. SDL and Win32 frontends rewritten to use it;
  headless CLI gained 2P coin/press/analog scripting.
- Builder/package renamed from Planet Harriers to Brave Firefighters
  (`bff_game.dll` / `libbff_game.so`, `braveff.zip`); seed list replaced
  with Brave Firefighters entry points (addresses only, no game data).
- Launcher/pause menu titles, program version string, and the Windows
  configuration-folder fallback name changed to Brave Firefighters.

## Not included

No game ROM/BIOS is included. The AOT module (`bff_game.dll` /
`libbff_game.so`) is generated locally from the user's own ROM by the
builder and must not be distributed.

## Post-0.1.0-test fixes (2026-12-28 / 2026-12-29)

- Segmented-model joint matrices: the engine overwrote each uploaded
  secondary (skinned joint) matrix with the primary modelview row;
  Brave Firefighters uploads secondary before primary, destroying all
  joint matrices (disconnected hose, displaced mayor arm). Overwrite
  removed; local matrix composed with primary only, matching Odin.
- Performance: geometry assembly (`gfx_build`) optimized
  (14.3 -> 4.0 ms/frame measured; single partition, translucent-only
  sort with precomputed depth key, lighting hoist); render frameskip
  when behind, simulation/audio stay at 60 fps. Gameplay ~60 fps on
  Vega 8 (real-machine verified).
- Settings UI mouse support: hover select, click execute/slider/tab,
  right-click back, wheel adjust (Win32 + SDL).
- Floor flicker: CP instruction 101 (Set Depth Bias) was ignored;
  now decoded and applied in Vulkan and software rendering.
- Repeated alarm/voice: AICA voices that end by themselves now clear
  KYONB (hardware/Flycast semantics); previously the music sequencer's
  KYONEX re-triggered finished one-shot channels (~every 0.9 s).
- Builder: call Windows `System32\tar.exe` by absolute path so an
  MSYS2/devkitPro `tar` on PATH cannot break compiler extraction.
- Trilingual settings UI (Traditional Chinese / Japanese / English,
  auto-detect, stored in `braveff.ini`); embedded Noto Sans CJK TC
  subset (OFL, see THIRD-PARTY-NOTICES.txt).
- Save/load states for players: F5 save, F9 load (F8 alias), 4 slots
  with timestamps, version header, incompatible/corrupt saves show a
  trilingual message instead of crashing.
