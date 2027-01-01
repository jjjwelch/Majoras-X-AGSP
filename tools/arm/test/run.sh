#!/bin/bash
# run.sh BIN NAME SECONDS -- one run of a link_test.py program under qemu-arm, in $RUNS/NAME (default /dev/shm/mm/run): mm.log, out.txt, shots/.
# INI="a=1 b=2" lines of mm.ini; SAVE=a save folder to start from; SB_*: testsdl.c, testgame.c. T=n: that many lines of the output are shown.
# QEMU_LD_PREFIX: an ARM hard-float root with Mesa (Ubuntu's armhf libegl1 libegl-mesa0 libgles2 libgl1-mesa-dri unpacked).
r=${RUNS:-/dev/shm/mm/run}/$2; here=$(cd "$(dirname "$0")/../../.." && pwd)
mkdir -p "$r/shots" "$r/save/saves"; find "$r/shots" "$r/save/saves" -type f -delete 2>/dev/null; rm -f "$r/mm.log" "$r/prof.txt" "$r/2ship2harkinian.json"
cp "$1" "$r/mm.arm"; for f in mm.o2r 2ship.o2r; do ln -sfn "${DATA:-$here/data}/$f" "$r/$f"; done
[ -n "$SAVE" ] && cp "$SAVE"/* "$r/save/saves/"
{ for k in $INI; do echo "$k"; done; echo "testclock=1"; } > "$r/mm.ini"
so=$here/build-arm/stub/libasound.so.2; src=$here/tools/arm/test/alsastub.c; mkdir -p "$here/build-arm/stub"
[ "$so" -nt "$src" ] || python3 -m ziglang cc -target arm-linux-gnueabihf.2.29 -mcpu=cortex_a7 -O1 -w -shared -Wl,-soname,libasound.so.2 -o "$so" "$src"
cp -f "$here/build-arm/link/libmali.so.1" "$here/build-arm/stub/"
cd "$r" || exit 1
export QEMU_LD_PREFIX=${QEMU_LD_PREFIX:-/root/arm/root} LIBGL_ALWAYS_SOFTWARE=1 GALLIUM_DRIVER=${GALLIUM_DRIVER:-softpipe} SB_SHOTDIR=shots
timeout -s KILL "$3" qemu-arm -E LD_LIBRARY_PATH="$here/build-arm/stub" ./mm.arm > out.txt 2>&1; echo "$2 rc $?"
{ grep -a -i "crash\|DROPPED\|shader:\|exception" mm.log; grep -a "TEST:" out.txt; } | tail -"${T:-6}"
