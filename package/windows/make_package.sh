#!/bin/bash
# Assembles the Windows package folder from the cross-built exe ($1, absolute
# path) into $2
# (default ../../dist/BraveFirefighters-Recomp). Reproduces the
# hand-assembled dist folder exactly: engine + builder only, no game code,
# no ROM, no bff_game.dll. Zip it yourself when needed, e.g.
#   (cd dist && zip -r BraveFirefighters-Recomp-win64.zip BraveFirefighters-Recomp)
set -e
cd "$(dirname "$(readlink -f "$0")")/../.."
EXE=$(readlink -f "$1"); OUT=${2:-dist/BraveFirefighters-Recomp}
rm -rf "$OUT"; mkdir -p "$OUT/roms" "$OUT/builder/sdk"
cp "$EXE" "$OUT/BraveFirefighters-Recomp.exe"
cp package/windows/BUILD_GAME.bat package/windows/README.txt \
   LICENSE THIRD-PARTY-NOTICES.txt "$OUT/"
cp package/PUT-ROM-HERE.txt "$OUT/roms/"
cp builder/build_game.ps1 builder/module.mk builder/seeds_hikaru.txt \
   "$OUT/builder/"
cp builder/sdk/blk_module_game.c builder/sdk/blockgen.c \
   builder/sdk/blockgen_ops.h builder/sdk/blockrt.h builder/sdk/optable.h \
   builder/sdk/phmod.h builder/sdk/sh4.h builder/sdk/sh4exec.h \
   builder/sdk/sh4sem.h "$OUT/builder/sdk/"
find "$OUT" -type d -exec chmod 755 {} +
find "$OUT" -type f -exec chmod 644 {} +
echo "package: $OUT"
