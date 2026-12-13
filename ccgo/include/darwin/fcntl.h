#ifndef _MW_DARWIN_FCNTL_H
#define _MW_DARWIN_FCNTL_H

#include <sys/types.h>

#define O_RDONLY    0x0000
#define O_WRONLY    0x0001
#define O_RDWR      0x0002
#define O_ACCMODE   0x0003
#define O_NONBLOCK  0x0004
#define O_APPEND    0x0008
#define O_SHLOCK    0x0010
#define O_EXLOCK    0x0020
#define O_ASYNC     0x0040
#define O_SYNC      0x0080
#define O_FSYNC     O_SYNC
#define O_NOFOLLOW  0x0100
#define O_CREAT     0x0200
#define O_TRUNC     0x0400
#define O_EXCL      0x0800
#define O_NOCTTY    0x20000
#define O_DIRECTORY 0x100000
#define O_SYMLINK   0x200000
#define O_DSYNC     0x400000
#define O_CLOEXEC   0x1000000

#define F_DUPFD         0
#define F_GETFD         1
#define F_SETFD         2
#define F_GETFL         3
#define F_SETFL         4
#define F_GETLK         7
#define F_SETLK         8
#define F_SETLKW        9
#define F_PREALLOCATE   42
#define F_FULLFSYNC     51
#define F_DUPFD_CLOEXEC 67

#define FD_CLOEXEC      1

#define F_RDLCK         1
#define F_UNLCK         2
#define F_WRLCK         3

#define F_ALLOCATECONTIG 0x00000002
#define F_ALLOCATEALL    0x00000004
#define F_PEOFPOSMODE    3
#define F_VOLPOSMODE     4

#define LOCK_SH 0x01
#define LOCK_EX 0x02
#define LOCK_NB 0x04
#define LOCK_UN 0x08

struct flock {
    off_t l_start;
    off_t l_len;
    pid_t l_pid;
    short l_type;
    short l_whence;
};

typedef struct fstore {
    unsigned int fst_flags;
    int          fst_posmode;
    off_t        fst_offset;
    off_t        fst_length;
    off_t        fst_bytesalloc;
} fstore_t;

int open(const char *path, int oflag, ...);
int fcntl(int fd, int cmd, ...);

#endif
