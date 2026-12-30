#!/bin/bash
# Assembles the Linux / SteamOS package folder in $1
# (default ../../dist/BraveFirefighters-Recomp-linux) from the built engine
# (emu/braveff). Reproduces the hand-assembled dist folder exactly:
# engine + builder only, no game code, no ROM, no libbff_game.so.
set -e
cd "$(dirname "$(readlink -f "$0")")/../.."
OUT=${1:-dist/BraveFirefighters-Recomp-linux}
rm -rf "$OUT"; mkdir -p "$OUT/roms" "$OUT/builder/sdk" "$OUT/lib"
cp emu/braveff "$OUT/"; strip "$OUT/braveff"
cp package/linux/BraveFirefighters.sh package/linux/build_game.sh \
   package/linux/README.txt LICENSE THIRD-PARTY-NOTICES.txt "$OUT/"
cp package/PUT-ROM-HERE.txt "$OUT/roms/"
cp builder/seeds_hikaru.txt "$OUT/builder/"
cp builder/sdk/blk_module_game.c builder/sdk/blockgen.c \
   builder/sdk/blockgen_ops.h builder/sdk/blockrt.h builder/sdk/optable.h \
   builder/sdk/phmod.h builder/sdk/sh4.h builder/sdk/sh4exec.h \
   builder/sdk/sh4sem.h "$OUT/builder/sdk/"
chmod 755 "$OUT/braveff" "$OUT/BraveFirefighters.sh" "$OUT/build_game.sh"
find "$OUT" -type d -exec chmod 755 {} +
find "$OUT" -type f ! -name braveff ! -name BraveFirefighters.sh \
  ! -name build_game.sh -exec chmod 644 {} +
echo "package: $OUT"
