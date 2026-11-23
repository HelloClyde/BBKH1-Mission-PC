#ifndef MISSION_FILE_IO_H
#define MISSION_FILE_IO_H
#include <stdint.h>
#include <stdio.h>
#ifdef _WIN32
#define mission_file_seek _fseeki64
#define mission_file_tell _ftelli64
#else
#include <sys/types.h>
_Static_assert(sizeof(off_t) >= 8, "Runtime terrain files require 64-bit file offsets");
#define mission_file_seek fseeko
#define mission_file_tell ftello
#endif
#endif
