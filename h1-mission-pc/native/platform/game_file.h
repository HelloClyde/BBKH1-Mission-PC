#ifndef MISSION_GAME_FILE_H
#define MISSION_GAME_FILE_H
#include <stddef.h>
#include <stdint.h>
typedef struct GameFile GameFile;
/** Read-only game data accepts indexed containers; save files keep ordinary writable stdio semantics. */
GameFile *game_file_open(const char *path,const char *mode);
size_t game_file_read(void *destination,size_t size,size_t count,GameFile *file);
size_t game_file_write(const void *source,size_t size,size_t count,GameFile *file);
int game_file_putc(int byte,GameFile *file);
int game_file_seek(GameFile *file,int64_t offset,int origin);
int64_t game_file_tell(GameFile *file);
int game_file_close(GameFile *file);
#endif
