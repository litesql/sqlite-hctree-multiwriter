#ifndef _MW_DARWIN_DIRENT_H
#define _MW_DARWIN_DIRENT_H

#include <stdint.h>
#include <sys/types.h>

struct dirent {
    uint64_t d_ino;
    uint64_t d_seekoff;
    uint16_t d_reclen;
    uint16_t d_namlen;
    uint8_t  d_type;
    char     d_name[1024];
};

typedef struct {
    int   __dd_fd;
    long  __dd_loc;
    long  __dd_size;
    char *__dd_buf;
    int   __dd_len;
} DIR;

DIR *opendir(const char *filename);
struct dirent *readdir(DIR *dirp);
int closedir(DIR *dirp);

#endif
