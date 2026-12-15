#!/usr/bin/env bash
set -euo pipefail
base=$(cd "$(dirname "$0")" && pwd)
mkdir -p /workspace/scratch
cd /workspace/scratch
bash "$base/deps.sh"
source "$base/env.sh"
while read -r hash url dest; do
  if [[ ! -f $dest ]]; then
    curl -fSL "$url" -o "$dest.part"
    mv "$dest.part" "$dest"
  fi
  echo "$hash  $dest" | sha256sum -c -
done < "$base/downloads"
chmod +x rpc.AppImage
./rpc.AppImage --appimage-extract >/dev/null
HOME=$PWD squashfs-root/AppRun --headless --version
tar xzf sdk.tar.gz
rev=045c225d176f381cae4484b867ce1f21907c2e86
if [[ ! -d PSL1GHT ]]; then
  git init PSL1GHT
  git -C PSL1GHT fetch --depth 1 https://github.com/ps3dev/PSL1GHT.git "$rev"
  git -C PSL1GHT checkout --detach FETCH_HEAD
fi
test "$(git -C PSL1GHT rev-parse HEAD)" = "$rev"
make -C PSL1GHT install-ctrl
make -C PSL1GHT -j4
make -C PSL1GHT install
make -C PSL1GHT/samples/input/padtest
