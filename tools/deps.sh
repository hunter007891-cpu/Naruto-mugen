set -eu
mkdir -p lists/partial deps
echo 'deb [signed-by=/usr/share/keyrings/debian-archive-keyring.gpg] https://deb.debian.org/debian trixie main non-free' > debian.list
opts=(-o Dir::Etc::sourcelist="$PWD/debian.list" -o Dir::Etc::sourceparts=- -o Dir::State::lists="$PWD/lists" -o Dir::Cache="$PWD")
apt-get "${opts[@]}" update
apt-get "${opts[@]}" download libelf-dev flex bison xvfb libxfont2 unrar xdotool libxdo3 pulseaudio libspeexdsp1
for pkg in libelf-dev_*.deb flex_*.deb bison_*.deb xvfb_*.deb libxfont2_*.deb unrar_*.deb xdotool_*.deb libxdo3_*.deb pulseaudio_*.deb libspeexdsp1_*.deb; do dpkg-deb -x "$pkg" deps; done
ln -sf /usr/lib/x86_64-linux-gnu/libelf.so.1 deps/usr/lib/x86_64-linux-gnu/libelf.so
