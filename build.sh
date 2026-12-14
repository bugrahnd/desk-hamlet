#!/bin/zsh
# Builds "Desk Hamlet.app" (Xcode command line tools; Python + Pillow + numpy for the art)
# ./build.sh        -> build/Desk Hamlet.app
# ./build.sh test   -> build/t/T (test hooks on)
set -e
cd "${0:A:h}"
[[ -f build/atlas.xz ]] || (cd assets && python3 build.py)
F=(-std=c++17 -O2 -mmacosx-version-min=11.0 -Wno-everything)
L=(-framework Cocoa -framework QuartzCore -framework CoreText -framework CoreServices -framework IOSurface -framework ImageIO -framework UserNotifications -lcompression)
make() { # arch, extra flag, output
  clang++ $F -arch $1 ${=2} -Isrc/mac -c src/koy.cpp -o build/koy.$1.o
  clang++ $F -arch $1 -fobjc-arc -c src/mac/mac.mm -o build/mac.$1.o
  clang++ -arch $1 -mmacosx-version-min=11.0 build/koy.$1.o build/mac.$1.o $L -o $3
}
if [[ $1 == test ]]; then
  mkdir -p build/t; make $(uname -m) -DKOYTEST build/t/T; cp build/*.xz build/koy.png build/t/; exit
fi
V=$(sed -n 's/^#define VER L"\(.*\)".*/\1/p' src/koy.cpp | tr -d '\r'); A="build/Desk Hamlet.app"
rm -rf $A; mkdir -p $A/Contents/{MacOS,Resources}
make arm64 "" build/h.arm64; make x86_64 "" build/h.x86_64
lipo -create build/h.arm64 build/h.x86_64 -output $A/Contents/MacOS/DeskHamlet; strip -x $A/Contents/MacOS/DeskHamlet
cp build/atlas.xz build/reg?.xz build/koy.png LICENSE $A/Contents/Resources/; cp -R assets/credits $A/Contents/Resources/
I=build/koy.iconset; rm -rf $I; mkdir $I
for n in 16 32 128 256; do
  sips -z $n $n build/koy.png --out $I/icon_${n}x$n.png >/dev/null
  sips -z $((n*2)) $((n*2)) build/koy.png --out $I/icon_${n}x$n@2x.png >/dev/null
done
iconutil -c icns $I -o $A/Contents/Resources/koy.icns
sed "s/@V@/$V/" src/mac/Info.plist > $A/Contents/Info.plist
codesign --force --sign - $A
