#ifndef _MW_DARWIN_PTHREAD_H
#define _MW_DARWIN_PTHREAD_H

#include <stddef.h>
#include <time.h>

struct _opaque_pthread_attr_t {
    long __sig;
    char __opaque[56];
};

struct _opaque_pthread_cond_t {
    long __sig;
    char __opaque[40];
};

struct _opaque_pthread_condattr_t {
    long __sig;
    char __opaque[8];
};

struct _opaque_pthread_mutex_t {
    long __sig;
    char __opaque[56];
};

struct _opaque_pthread_mutexattr_t {
    long __sig;
    char __opaque[8];
};

struct _opaque_pthread_once_t {
    long __sig;
    char __opaque[8];
};

struct _opaque_pthread_rwlock_t {
    long __sig;
    char __opaque[192];
};

struct _opaque_pthread_rwlockattr_t {
    long __sig;
    char __opaque[16];
};

struct _opaque_pthread_t {
    long  __sig;
    void *__cleanup_stack;
    char  __opaque[8176];
};

typedef struct _opaque_pthread_attr_t       pthread_attr_t;
typedef struct _opaque_pthread_cond_t       pthread_cond_t;
typedef struct _opaque_pthread_condattr_t   pthread_condattr_t;
typedef unsigned long                       pthread_key_t;
typedef struct _opaque_pthread_mutex_t      pthread_mutex_t;
typedef struct _opaque_pthread_mutexattr_t  pthread_mutexattr_t;
typedef struct _opaque_pthread_once_t       pthread_once_t;
typedef struct _opaque_pthread_rwlock_t     pthread_rwlock_t;
typedef struct _opaque_pthread_rwlockattr_t pthread_rwlockattr_t;
typedef struct _opaque_pthread_t           *pthread_t;

#define PTHREAD_MUTEX_NORMAL     0
#define PTHREAD_MUTEX_ERRORCHECK 1
#define PTHREAD_MUTEX_RECURSIVE  2
#define PTHREAD_MUTEX_DEFAULT    PTHREAD_MUTEX_NORMAL

#define PTHREAD_CREATE_JOINABLE  1
#define PTHREAD_CREATE_DETACHED  2

#define PTHREAD_MUTEX_INITIALIZER { 0x32AAABA7, { 0 } }
#define PTHREAD_COND_INITIALIZER  { 0x3CB0B1BB, { 0 } }
#define PTHREAD_ONCE_INIT         { 0x30B1BCBA, { 0 } }

int pthread_attr_init(pthread_attr_t *attr);
int pthread_attr_destroy(pthread_attr_t *attr);
int pthread_attr_setdetachstate(pthread_attr_t *attr, int detachstate);

int pthread_create(pthread_t *thread, const pthread_attr_t *attr, void *(*start_routine)(void *), void *arg);
int pthread_join(pthread_t thread, void **value_ptr);
int pthread_detach(pthread_t thread);
pthread_t pthread_self(void);
int pthread_equal(pthread_t t1, pthread_t t2);

int pthread_mutex_init(pthread_mutex_t *mutex, const pthread_mutexattr_t *attr);
int pthread_mutex_destroy(pthread_mutex_t *mutex);
int pthread_mutex_lock(pthread_mutex_t *mutex);
int pthread_mutex_trylock(pthread_mutex_t *mutex);
int pthread_mutex_unlock(pthread_mutex_t *mutex);

int pthread_mutexattr_init(pthread_mutexattr_t *attr);
int pthread_mutexattr_destroy(pthread_mutexattr_t *attr);
int pthread_mutexattr_settype(pthread_mutexattr_t *attr, int type);

int pthread_cond_init(pthread_cond_t *cond, const pthread_condattr_t *attr);
int pthread_cond_destroy(pthread_cond_t *cond);
int pthread_cond_wait(pthread_cond_t *cond, pthread_mutex_t *mutex);
int pthread_cond_timedwait(pthread_cond_t *cond, pthread_mutex_t *mutex, const struct timespec *abstime);
int pthread_cond_signal(pthread_cond_t *cond);
int pthread_cond_broadcast(pthread_cond_t *cond);

int pthread_key_create(pthread_key_t *key, void (*destructor)(void *));
int pthread_key_delete(pthread_key_t key);
void *pthread_getspecific(pthread_key_t key);
int pthread_setspecific(pthread_key_t key, const void *value);

int pthread_once(pthread_once_t *once_control, void (*init_routine)(void));
int pthread_atfork(void (*prepare)(void), void (*parent)(void), void (*child)(void));

#endif
