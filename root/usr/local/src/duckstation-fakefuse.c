#define _GNU_SOURCE
#include <dlfcn.h>
#include <string.h>
#include <sys/vfs.h>

#define FUSE_SUPER_MAGIC 0x65735546

static const char prefix[] = "/opt/duckstation/";

static int is_duckstation(const char *path)
{
    return path && strncmp(path, prefix, sizeof(prefix) - 1) == 0;
}

int statfs(const char *path, struct statfs *buf)
{
    static int (*real)(const char *, struct statfs *);
    if (!real)
        real = dlsym(RTLD_NEXT, "statfs");
    int ret = real(path, buf);
    if (ret == 0 && is_duckstation(path))
        buf->f_type = FUSE_SUPER_MAGIC;
    return ret;
}

int statfs64(const char *path, struct statfs64 *buf)
{
    static int (*real)(const char *, struct statfs64 *);
    if (!real)
        real = dlsym(RTLD_NEXT, "statfs64");
    int ret = real(path, buf);
    if (ret == 0 && is_duckstation(path))
        buf->f_type = FUSE_SUPER_MAGIC;
    return ret;
}
