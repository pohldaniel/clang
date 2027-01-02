clang++^
 -I "./include"^
 -I "../libdetour/include"^
 src/DetourCrowd.cpp^
 src/DetourLocalBoundary.cpp^
 src/DetourObstacleAvoidance.cpp^
 src/DetourPathCorridor.cpp^
 src/DetourPathQueue.cpp^
 src/DetourProximityGrid.cpp^
 -D_CRT_SECURE_NO_WARNINGS^
 -fms-runtime-lib=dll^
 -D_MD -O3 -std=c++17 -c

llvm-ar^
 qc libdetourcrowd.lib^
 DetourCrowd.o^
 DetourLocalBoundary.o^
 DetourObstacleAvoidance.o^
 DetourPathCorridor.o^
 DetourPathQueue.o^
 DetourProximityGrid.o
 
llvm-ranlib^
 libdetourcrowd.lib

copy "libdetourcrowd.lib" "..\lib\" 

DEL /S/Q *.o
DEL /S/Q libdetourcrowd.lib