clang++^
 -I "./include"^
 -I "../libdetour/include"^
 src/DetourCrowd.cpp^
 src/DetourLocalBoundary.cpp^
 src/DetourObstacleAvoidance.cpp^
 src/DetourPathCorridor.cpp^
 src/DetourPathQueue.cpp^
 src/DetourProximityGrid.cpp^
 -DUNICODE -D_CRT_SECURE_NO_WARNINGS^
 -O3 -D_MD -Xclang --dependent-lib=msvcrt -std=c++17 -c

clang++^
 -shared -fuse-ld=lld-link^
 -Xlinker /MANIFEST:EMBED^
 -Xlinker /implib:detourcrowd.lib^
 -L "../lib"^
 DetourCrowd.o^
 DetourLocalBoundary.o^
 DetourObstacleAvoidance.o^
 DetourPathCorridor.o^
 DetourPathQueue.o^
 DetourProximityGrid.o^
 -ldetour^
 -o detourcrowd.dll

copy "detourcrowd.lib" "..\lib\"
copy "detourcrowd.dll" "..\lib\"

DEL /Q *.o
DEL /Q detourcrowd.dll
DEL /Q detourcrowd.lib