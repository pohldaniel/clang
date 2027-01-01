clang++^
 -I "./include"^
 src/DetourAlloc.cpp^
 src/DetourAssert.cpp^
 src/DetourCommon.cpp^
 src/DetourNavMesh.cpp^
 src/DetourNavMeshBuilder.cpp^
 src/DetourNavMeshQuery.cpp^
 src/DetourNode.cpp^
 -DUNICODE -D_CRT_SECURE_NO_WARNINGS^
 -O3 -D_MD -Xclang --dependent-lib=msvcrt -std=c++17 -c

clang++^
 -shared -fuse-ld=lld-link^
 -Xlinker /MANIFEST:EMBED^
 -Xlinker /implib:detour.lib^
 DetourAlloc.o^
 DetourAssert.o^
 DetourCommon.o^
 DetourNavMesh.o^
 DetourNavMeshBuilder.o^
 DetourNavMeshQuery.o^
 DetourNode.o
 -o detour.dll

copy "detour.lib" "..\lib\"
copy "detour.dll" "..\lib\"

DEL /Q *.o
DEL /Q detour.dll
DEL /Q detour.lib