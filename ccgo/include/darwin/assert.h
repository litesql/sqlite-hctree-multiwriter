#ifndef _MW_DARWIN_ASSERT_H
#define _MW_DARWIN_ASSERT_H

void __assert_rtn(const char *, const char *, int, const char *) __attribute__((__noreturn__));

#ifdef NDEBUG
#define assert(e) ((void)0)
#else
#define assert(e) (__builtin_expect(!(e), 0) ? __assert_rtn(__func__, __FILE__, __LINE__, #e) : (void)0)
#endif

#endif
