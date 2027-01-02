clang++^
 -I "./include"^
 src/DetourAlloc.cpp^
 src/DetourAssert.cpp^
 src/DetourCommon.cpp^
 src/DetourNavMesh.cpp^
 src/DetourNavMeshBuilder.cpp^
 src/DetourNavMeshQuery.cpp^
 src/DetourNode.cpp^
 -D_CRT_SECURE_NO_WARNINGS^
 -fms-runtime-lib=dll^
 -D_MD -O3 -std=c++17 -c

llvm-ar^
 qc libdetour.lib^
 DetourAlloc.o^
 DetourAssert.o^
 DetourCommon.o^
 DetourNavMesh.o^
 DetourNavMeshBuilder.o^
 DetourNavMeshQuery.o^
 DetourNode.o
 
llvm-ranlib^
 libdetour.lib

copy "libdetour.lib" "..\lib\" 

DEL /S/Q *.o
DEL /S/Q libdetour.lib