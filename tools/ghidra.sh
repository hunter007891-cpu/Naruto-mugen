#!/usr/bin/env bash
set -eu
cd /workspace/scratch
zip=ghidra_12.2_PUBLIC_20261016.zip
if [[ ! -f "$zip" ]]; then
  curl -fLsS "https://github.com/NationalSecurityAgency/ghidra/releases/download/Ghidra_12.2_build/$zip" -o "$zip.part"
  mv "$zip.part" "$zip"
fi
echo "2c2cd776db3c1f6a097ba418922378ac3649cadd5e844a6f5f088ae628a7be67  $zip" | sha256sum -c -
unzip -qo "$zip"
if [[ ! -f jdk25.tar.gz ]]; then
  curl -fsSL 'https://github.com/adoptium/temurin25-binaries/releases/download/jdk-25.0.5.1%2B2/OpenJDK25U-jdk_x64_linux_hotspot_25.0.5.1_2.tar.gz' -o jdk25.tar.gz.part
  mv jdk25.tar.gz.part jdk25.tar.gz
fi
echo '760f91b22c3efc9bd1b64ff950598231be82928cc807e30691a0e7a2995a62c0  jdk25.tar.gz' | sha256sum -c -
mkdir -p jdk25
tar -xzf jdk25.tar.gz --strip-components=1 -C jdk25
jdk25/bin/java -version
