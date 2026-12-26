#!/bin/bash
# runs make in devkitPro's msys2 shell.  usage: bash make.sh [make args]
D=$(cd "$(dirname "$0")" && pwd)/games/crazy_penguin
/c/devkitPro/msys2/usr/bin/bash -lc "cd '$(cygpath -m "$D")' && export DEVKITPRO=/opt/devkitpro DEVKITARM=/opt/devkitpro/devkitARM && export PATH=/opt/devkitpro/devkitARM/bin:/opt/devkitpro/tools/bin:\$PATH:/c/msys64/ucrt64/bin && make -j10 PYTHON='${J2_PYTHON:-$HOME/Projects/.venv-j2cpp/Scripts/python.exe} -I' $* 2>&1 | grep -E 'rror|undefined|No |not found' ; ls -la *.nds"
