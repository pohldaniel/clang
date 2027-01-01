clang++^
 -I "./include"^
 -I "../libdetour/include"^
 src/DetourTileCache.cpp^
 src/DetourTileCacheBuilder.cpp^
 -DUNICODE -D_CRT_SECURE_NO_WARNINGS^
 -O3 -D_MD -Xclang --dependent-lib=msvcrt -std=c++17 -c

clang++^
 -shared -fuse-ld=lld-link^
 -Xlinker /MANIFEST:EMBED^
 -Xlinker /implib:detourtilecache.lib^
 -L "../lib"^
 DetourTileCache.o^
 DetourTileCacheBuilder.o^
 -ldetour^
 -o detourtilecache.dll

copy "detourtilecache.lib" "..\lib\"
copy "detourtilecache.dll" "..\lib\"

DEL /Q *.o
DEL /Q detourtilecache.dll
DEL /Q detourtilecache.lib