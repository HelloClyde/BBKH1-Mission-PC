#include "internal.h"

/* 按 SDL 的 UTF-8 路径约定打开主机文件。 */
H1PcFile *h1_pc_file_open(const char *path, const char *mode)
{
    return SDL_RWFromFile(path, mode);
}

/* 关闭 SDL 文件，返回关闭操作的状态。 */
int h1_pc_file_close(H1PcFile *file)
{
    return SDL_RWclose(file);
}

/* 读取指定数量的定长元素。 */
size_t h1_pc_file_read(H1PcFile *file, void *data, size_t size, size_t count)
{
    return SDL_RWread(file, data, size, count);
}

/* 将指定数量的定长元素写入文件。 */
size_t h1_pc_file_write(H1PcFile *file, const void *data, size_t size, size_t count)
{
    return SDL_RWwrite(file, data, size, count);
}

/* 移动文件位置，返回实际的绝对偏移。 */
int64_t h1_pc_file_seek(H1PcFile *file, int64_t offset, H1PcSeek origin)
{
    static const int whence[] = {RW_SEEK_SET, RW_SEEK_CUR, RW_SEEK_END};
    if ((unsigned)origin >= sizeof(whence) / sizeof(whence[0])) {
        return SDL_SetError("Invalid H1 file seek origin");
    }
    return SDL_RWseek(file, offset, whence[origin]);
}
