# Building Brave Firefighters Recomp 0.1.0-test

This is the corresponding source for the Brave Firefighters Recomp
0.1.0-test binaries. It is a modified fork of Pocket_lucho's Planet
Harriers Recomp (GPL v2, see `LICENSE` and `CHANGES.md`). No game ROM/BIOS
is included; you must supply your own `braveff.zip` (and `hikaru.zip` for a
split set) at run time.

## Prerequisites

- Linux build: a C compiler, SDL2 development headers are fetched by the
  script below, and the Vulkan loader/headers. The resulting binary links
  the system `libSDL2-2.0.so.0`, `libz`, `libm`, and `libc`, and needs
  glibc 2.38 or newer when built on Ubuntu 24.04.
- Windows cross-build: llvm-mingw 20251104 (UCRT, x86_64).
- Shader changes only: `glslangValidator` (the pre-generated SPIR-V headers
  in `emu/shaders/` are included, so an unmodified build does not need it).

## Fetch build-time headers

```sh
third_party/fetch_deps.sh
```

This clones the pinned SDL2 (`release-2.30.0`) and Vulkan-Headers
(`v1.4.367`) header repositories into `third_party/`. They are build-time
dependencies and are not part of this source package.

## Linux

```sh
cd emu
make braveff
```

This produces `emu/braveff`. Put your ROM in a `roms/` folder next to the
binary (or pass the path as documented by the program) and run it. The
first run uses the interpreter; run the package's `build_game.sh` to
generate the AOT module `libbff_game.so` from your own ROM.

## Windows (cross-compile from Linux)

```sh
cd emu
TC=/path/to/llvm-mingw-20251104-ucrt-x86_64 bash build_win.sh
```

This produces `emu/win64/BraveFirefighters-Recomp.exe`. The AOT module
`bff_game.dll` is generated on the user's PC by `BUILD_GAME.bat` /
`builder/build_game.ps1` from the user's own ROM.

## Builder / seeds

`builder/seeds_hikaru.txt` contains code entry-point addresses only
(cpu number + address), no game data. The builder dumps the program from
the user's ROM, generates C with `blockgen`, and compiles the module
locally. Generated files under `builder/gen/`, `builder/obj/`, and
`builder/work/` are derived from the ROM and must not be distributed.
