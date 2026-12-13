#ifndef _MW_DARWIN_UNISTD_H
#define _MW_DARWIN_UNISTD_H

#include <stddef.h>
#include <sys/types.h>

#define STDIN_FILENO  0
#define STDOUT_FILENO 1
#define STDERR_FILENO 2

#define F_OK 0
#define X_OK 1
#define W_OK 2
#define R_OK 4

#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2

#define _SC_OPEN_MAX         5
#define _SC_PAGESIZE         29
#define _SC_PAGE_SIZE        _SC_PAGESIZE
#define _SC_IOV_MAX          56
#define _SC_NPROCESSORS_CONF 57
#define _SC_NPROCESSORS_ONLN 58

int access(const char *path, int mode);
int close(int fd);
ssize_t read(int fd, void *buf, size_t nbyte);
ssize_t write(int fd, const void *buf, size_t nbyte);
ssize_t pread(int fd, void *buf, size_t nbyte, off_t offset);
ssize_t pwrite(int fd, const void *buf, size_t nbyte, off_t offset);
off_t lseek(int fd, off_t offset, int whence);
int fsync(int fd);
int ftruncate(int fd, off_t length);
int unlink(const char *path);
int rmdir(const char *path);
char *getcwd(char *buf, size_t size);
pid_t getpid(void);
uid_t geteuid(void);
long sysconf(int name);
int usleep(useconds_t useconds);
void _exit(int status) __attribute__((__noreturn__));

#endif
