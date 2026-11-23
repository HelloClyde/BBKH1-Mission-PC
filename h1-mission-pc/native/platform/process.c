#include "platform/process.h"
#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#include <direct.h>

/** Preserve the original Windows unattended crash reporting behavior. */
static LONG WINAPI report_unhandled_exception(EXCEPTION_POINTERS *exception)
{
    fprintf(stderr, "Native exception %08lx at %p\n", exception->ExceptionRecord->ExceptionCode,
            exception->ExceptionRecord->ExceptionAddress);
    fflush(NULL);
    ExitProcess(1);
    return EXCEPTION_EXECUTE_HANDLER;
}
#else
#include <sys/mman.h>
#include <unistd.h>
#endif

void platform_process_initialize(void)
{
#ifdef _WIN32
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    SetUnhandledExceptionFilter(report_unhandled_exception);
#endif
}

int platform_process_data_root(const char *path)
{
#ifdef _WIN32
    int result = _chdir(path);
#else
    int result = chdir(path);
#endif
    if (result) perror("Cannot open game data directory");
    return result == 0;
}

void *platform_reserve_data(void *address, size_t size)
{
#ifdef _WIN32
    void *allocated = VirtualAlloc(address, size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
#else
    /* A hint preserves existing mappings. Never use destructive MAP_FIXED here. */
    void *allocated = mmap(address, size, PROT_READ | PROT_WRITE,
                           MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (allocated == MAP_FAILED) allocated = NULL;
#endif
    if (allocated != address) {
        if (allocated) platform_release_data(allocated, size);
        fprintf(stderr, "Unable to reserve recovered data layout at %p\n", address);
        return NULL;
    }
    return allocated;
}

void platform_release_data(void *address, size_t size)
{
#ifdef _WIN32
    (void)size;
    VirtualFree(address, 0, MEM_RELEASE);
#else
    munmap(address, size);
#endif
}
