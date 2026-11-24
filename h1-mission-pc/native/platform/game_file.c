#include "platform/game_file.h"
#include "platform/asset_file.h"
#include "platform/file_io.h"
#include <stdlib.h>
#include <string.h>
#include <errno.h>
struct GameFile {FILE *writable;AssetFile *reader;};

/** The same logical file operations serve original archives and losslessly compressed base data. */
GameFile *game_file_open(const char *path,const char *mode)
{
    GameFile *file=calloc(1,sizeof(*file));if(!file)return NULL;
    if(!strcmp(mode,"rb"))file->reader=asset_file_open(path,"rb");
    else file->writable=fopen(path,mode);
    if(!file->reader && !file->writable) {free(file);return NULL;}
    return file;
}
size_t game_file_read(void *destination,size_t size,size_t count,GameFile *file)
{return file->reader?asset_file_read(destination,size,count,file->reader):fread(destination,size,count,file->writable);}
size_t game_file_write(const void *source,size_t size,size_t count,GameFile *file)
{if(file->reader){errno=EBADF;return 0;}return fwrite(source,size,count,file->writable);}
int game_file_putc(int byte,GameFile *file)
{if(file->reader){errno=EBADF;return EOF;}return fputc(byte,file->writable);}
int game_file_seek(GameFile *file,int64_t offset,int origin)
{return file->reader?asset_file_seek(file->reader,offset,origin):mission_file_seek(file->writable,offset,origin);}
int64_t game_file_tell(GameFile *file)
{return file->reader?asset_file_tell(file->reader):mission_file_tell(file->writable);}
int game_file_close(GameFile *file)
{if(!file)return 0;int result=file->reader?asset_file_close(file->reader):fclose(file->writable);free(file);return result;}
