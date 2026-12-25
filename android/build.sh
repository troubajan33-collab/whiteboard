#!/bin/bash
# Sestaví Tabule.apk. Potřebuje: aapt apksigner zipalign libandroid-23-java dalvik-exchange a JDK.
set -e; cd "$(dirname "$0")"; J=/usr/lib/android-sdk/platforms/android-23/android.jar
rm -rf out; mkdir -p out/c out/assets; cp ../index.html out/assets/
javac --release 8 -Xlint:-options -encoding UTF-8 -cp $J -d out/c $(find src -name '*.java')
dalvik-exchange --dex --min-sdk-version=24 --output=out/classes.dex out/c
aapt package -f -M AndroidManifest.xml -S res -A out/assets -I $J -0 arsc -F out/a.apk
(cd out && aapt add a.apk classes.dex >/dev/null); zipalign -f -p 4 out/a.apk out/b.apk
[ -f key.jks ] || keytool -genkeypair -keystore key.jks -storepass tabule123 -alias t -keyalg RSA -keysize 2048 -validity 20000 -dname CN=Tabule
apksigner sign --ks key.jks --ks-pass pass:tabule123 --out ../Tabule.apk out/b.apk; rm -rf out ../Tabule.apk.idsig
