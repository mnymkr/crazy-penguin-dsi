#!/bin/bash
# PC test build (headless).  usage: bash host.sh NAME [defines]   -> host/NAME.exe
cd "$(dirname "$0")"; export PATH=/c/msys64/ucrt64/bin:$PATH; N=$1; export O=host/$N; mkdir -p $O; shift
export F="-O2 -std=gnu++20 -fwrapv -fno-strict-aliasing -w $* -Igames/crazy_penguin -Igames/crazy_penguin/gen -Iruntime"
[ "$(cat $O/flags 2>/dev/null)" = "$F" ] || { rm -f $O/*.o; echo "$F" > $O/flags; }
HDR=$(ls -t runtime/*.h runtime/*.hpp games/crazy_penguin/*.h games/crazy_penguin/gen/*.h | head -1)
[ -f work/dbg.cpp ] && X=work/dbg.cpp
S="$X games/crazy_penguin/gen/*.cpp games/crazy_penguin/touch.cpp"; for r in jrt midp midp2 hw_audio gpu plat_host; do S="$S runtime/$r.cpp"; done
for f in $S; do o=$O/$(basename $f .cpp).o; [ $o -nt $f ] && [ $o -nt $HDR ] || echo $f; done | xargs -r -P 10 -I{} bash -c 'g++ $F -c {} -o $O/$(basename {} .cpp).o 2>&1 | grep -E "error|undefined"'
g++ -static -o host/$N.exe $O/*.o -lz -lpthread 2>&1 | grep -E "error|undefined"; ls -la host/$N.exe
