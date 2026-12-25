#!/bin/bash
# Sestaví Tabule.exe (balíček gcc-mingw-w64-x86-64-win32)
set -e; cd "$(dirname "$0")"; P=x86_64-w64-mingw32
$P-windres app.rc -O coff -o app.o
$P-gcc -O2 -s -municode -mwindows -static main.c app.o -o ../Tabule.exe -lshell32 -luser32 -lgdi32 -ladvapi32
rm app.o
