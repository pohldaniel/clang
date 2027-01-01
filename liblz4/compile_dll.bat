clang^
 -I "./include"^
 src/lz4.c^
 src/lz4frame.c^
 src/lz4hc.c^
 src/xxhash.c^
 -DUNICODE -D_CRT_SECURE_NO_WARNINGS -DLZ4_DLL_EXPORT=1^
 -O3 -D_MD -Xclang --dependent-lib=msvcrt -std=c17 -c

clang++^
 -Xlinker /MANIFEST:EMBED -Xlinker /implib:lz4.lib^
 -nostartfiles -nostdlib -O3 -D_MD -Xclang --dependent-lib=msvcrt -fuse-ld=lld-link -shared^
 -luser32 -lgdi32 -lwinspool -lshell32^
 lz4.o^
 lz4frame.o^
 lz4hc.o^
 xxhash.o^
 -o lz4.dll

copy "lz4.lib" "..\lib\" 
copy "lz4.dll" "..\lib\" 

DEL /S/Q *.o
DEL /S/Q lz4.dll
DEL /S/Q lz4.lib