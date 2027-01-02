clang++^
 -I "./include"^
 src/Recast.cpp^
 src/RecastAlloc.cpp^
 src/RecastArea.cpp^
 src/RecastAssert.cpp^
 src/RecastContour.cpp^
 src/RecastFilter.cpp^
 src/RecastLayers.cpp^
 src/RecastMesh.cpp^
 src/RecastMeshDetail.cpp^
 src/RecastRasterization.cpp^
 src/RecastRegion.cpp^
 -D_CRT_SECURE_NO_WARNINGS^
 -fms-runtime-lib=dll^
 -D_MD -O3 -std=c++17 -c

llvm-ar^
 qc librecast.lib^
 Recast.o^
 RecastAlloc.o^
 RecastArea.o^
 RecastAssert.o^
 RecastContour.o^
 RecastFilter.o^
 RecastLayers.o^
 RecastMesh.o^
 RecastMeshDetail.o^
 RecastRasterization.o^
 RecastRegion.o

llvm-ranlib^
 librecast.lib

copy "librecast.lib" "..\lib\" 

DEL /S/Q *.o
DEL /S/Q librecast.lib