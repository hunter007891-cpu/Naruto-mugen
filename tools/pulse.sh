#!/usr/bin/env bash
set -eu
cd /workspace/scratch
mkdir -p pa
export HOME=$PWD
export XDG_RUNTIME_DIR=$PWD/pa
export LD_LIBRARY_PATH=$PWD/deps/usr/lib/x86_64-linux-gnu:$PWD/deps/usr/lib/x86_64-linux-gnu/pulseaudio:$PWD/deps/usr/lib/pulse-17.0+dfsg1/modules
exec deps/usr/bin/pulseaudio -n -p "$PWD/deps/usr/lib/pulse-17.0+dfsg1/modules" --exit-idle-time=-1 --disable-shm -L "module-native-protocol-unix socket=$PWD/pa/socket" -L "module-null-sink sink_name=Game rate=48000" >pa.log 2>&1
