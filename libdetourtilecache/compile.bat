clang++^
 -I "./include"^
 -I "../libdetour/include"^
 src/DetourTileCache.cpp^
 src/DetourTileCacheBuilder.cpp^
 -D_CRT_SECURE_NO_WARNINGS^
 -fms-runtime-lib=dll^
 -D_MD -O3 -std=c++17 -c

llvm-ar^
 qc libdetourtilecache.lib^
 DetourTileCache.o^
 DetourTileCacheBuilder.o
 
llvm-ranlib^
 libdetourtilecache.lib

copy "libdetourtilecache.lib" "..\lib\" 

DEL /S/Q *.o
DEL /S/Q libdetourtilecache.lib