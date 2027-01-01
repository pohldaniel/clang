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
 -DUNICODE -D_CRT_SECURE_NO_WARNINGS^
 -O3 -D_MD -Xclang --dependent-lib=msvcrt -std=c++17 -c

clang++^
 -shared -fuse-ld=lld-link^
 -Xlinker /MANIFEST:EMBED^
 -Xlinker /implib:recast.lib^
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
 RecastRegion.o^
 -o recast.dll

copy "recast.lib" "..\lib\"
copy "recast.dll" "..\lib\"

DEL /Q *.o
DEL /Q recast.dll
DEL /Q recast.lib