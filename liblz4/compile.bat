clang^
 -I "./include"^
 src/lz4.c^
 src/lz4frame.c^
 src/lz4hc.c^
 src/xxhash.c^
 -D_CRT_SECURE_NO_WARNINGS^
 -D_MD -O3 -std=c17 -c

llvm-ar^
 qc liblz4.lib^
 lz4.o^
 lz4frame.o^
 lz4hc.o^
 xxhash.o

llvm-ranlib^
 liblz4.lib

copy "liblz4.lib" "..\lib\" 

DEL /S/Q *.o
DEL /S/Q liblz4.lib