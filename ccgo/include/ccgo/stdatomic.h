#ifndef _MW_CCGO_STDATOMIC_H
#define _MW_CCGO_STDATOMIC_H

typedef enum memory_order {
    memory_order_relaxed = __ATOMIC_RELAXED,
    memory_order_consume = __ATOMIC_CONSUME,
    memory_order_acquire = __ATOMIC_ACQUIRE,
    memory_order_release = __ATOMIC_RELEASE,
    memory_order_acq_rel = __ATOMIC_ACQ_REL,
    memory_order_seq_cst = __ATOMIC_SEQ_CST
} memory_order;

typedef _Atomic _Bool              atomic_bool;
typedef _Atomic char               atomic_char;
typedef _Atomic signed char        atomic_schar;
typedef _Atomic unsigned char      atomic_uchar;
typedef _Atomic short              atomic_short;
typedef _Atomic unsigned short     atomic_ushort;
typedef _Atomic int                atomic_int;
typedef _Atomic unsigned int       atomic_uint;
typedef _Atomic long               atomic_long;
typedef _Atomic unsigned long      atomic_ulong;
typedef _Atomic long long          atomic_llong;
typedef _Atomic unsigned long long atomic_ullong;
typedef _Atomic __INTPTR_TYPE__    atomic_intptr_t;
typedef _Atomic __UINTPTR_TYPE__   atomic_uintptr_t;
typedef _Atomic __SIZE_TYPE__      atomic_size_t;
typedef _Atomic __PTRDIFF_TYPE__   atomic_ptrdiff_t;

#define ATOMIC_VAR_INIT(v) (v)

#define ATOMIC_BOOL_LOCK_FREE    __GCC_ATOMIC_BOOL_LOCK_FREE
#define ATOMIC_CHAR_LOCK_FREE    __GCC_ATOMIC_CHAR_LOCK_FREE
#define ATOMIC_CHAR16_T_LOCK_FREE __GCC_ATOMIC_CHAR16_T_LOCK_FREE
#define ATOMIC_CHAR32_T_LOCK_FREE __GCC_ATOMIC_CHAR32_T_LOCK_FREE
#define ATOMIC_WCHAR_T_LOCK_FREE __GCC_ATOMIC_WCHAR_T_LOCK_FREE
#define ATOMIC_SHORT_LOCK_FREE   __GCC_ATOMIC_SHORT_LOCK_FREE
#define ATOMIC_INT_LOCK_FREE     __GCC_ATOMIC_INT_LOCK_FREE
#define ATOMIC_LONG_LOCK_FREE    __GCC_ATOMIC_LONG_LOCK_FREE
#define ATOMIC_LLONG_LOCK_FREE   __GCC_ATOMIC_LLONG_LOCK_FREE
#define ATOMIC_POINTER_LOCK_FREE __GCC_ATOMIC_POINTER_LOCK_FREE

extern void atomic_thread_fence(memory_order);
extern void atomic_signal_fence(memory_order);
#define atomic_thread_fence(mo) __atomic_thread_fence(mo)
#define atomic_signal_fence(mo) __atomic_signal_fence(mo)

#define atomic_store_explicit(ptr, val, mo) __extension__ ({ \
    __auto_type __mw_ap = (ptr); \
    __typeof__((void)0, *__mw_ap) __mw_av = (val); \
    __atomic_store(__mw_ap, &__mw_av, (mo)); \
})
#define atomic_store(ptr, val) atomic_store_explicit((ptr), (val), __ATOMIC_SEQ_CST)
#define atomic_init(ptr, val)  atomic_store_explicit((ptr), (val), __ATOMIC_RELAXED)

#define atomic_load_explicit(ptr, mo) __extension__ ({ \
    __auto_type __mw_ap = (ptr); \
    __typeof__((void)0, *__mw_ap) __mw_ar; \
    __atomic_load(__mw_ap, &__mw_ar, (mo)); \
    __mw_ar; \
})
#define atomic_load(ptr) atomic_load_explicit((ptr), __ATOMIC_SEQ_CST)

#define atomic_exchange_explicit(ptr, val, mo) __extension__ ({ \
    __auto_type __mw_ap = (ptr); \
    __typeof__((void)0, *__mw_ap) __mw_av = (val); \
    __typeof__((void)0, *__mw_ap) __mw_ar; \
    __atomic_exchange(__mw_ap, &__mw_av, &__mw_ar, (mo)); \
    __mw_ar; \
})
#define atomic_exchange(ptr, val) atomic_exchange_explicit((ptr), (val), __ATOMIC_SEQ_CST)

#define atomic_compare_exchange_strong_explicit(ptr, exp, des, suc, fail) __extension__ ({ \
    __auto_type __mw_ap = (ptr); \
    __typeof__((void)0, *__mw_ap) __mw_ad = (des); \
    __atomic_compare_exchange(__mw_ap, (exp), &__mw_ad, 0, (suc), (fail)); \
})
#define atomic_compare_exchange_strong(ptr, exp, des) \
    atomic_compare_exchange_strong_explicit((ptr), (exp), (des), __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)

#define atomic_compare_exchange_weak_explicit(ptr, exp, des, suc, fail) __extension__ ({ \
    __auto_type __mw_ap = (ptr); \
    __typeof__((void)0, *__mw_ap) __mw_ad = (des); \
    __atomic_compare_exchange(__mw_ap, (exp), &__mw_ad, 1, (suc), (fail)); \
})
#define atomic_compare_exchange_weak(ptr, exp, des) \
    atomic_compare_exchange_weak_explicit((ptr), (exp), (des), __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)

#define atomic_fetch_add_explicit(ptr, val, mo) __atomic_fetch_add((ptr), (val), (mo))
#define atomic_fetch_add(ptr, val)              __atomic_fetch_add((ptr), (val), __ATOMIC_SEQ_CST)
#define atomic_fetch_sub_explicit(ptr, val, mo) __atomic_fetch_sub((ptr), (val), (mo))
#define atomic_fetch_sub(ptr, val)              __atomic_fetch_sub((ptr), (val), __ATOMIC_SEQ_CST)
#define atomic_fetch_or_explicit(ptr, val, mo)  __atomic_fetch_or((ptr), (val), (mo))
#define atomic_fetch_or(ptr, val)               __atomic_fetch_or((ptr), (val), __ATOMIC_SEQ_CST)
#define atomic_fetch_xor_explicit(ptr, val, mo) __atomic_fetch_xor((ptr), (val), (mo))
#define atomic_fetch_xor(ptr, val)              __atomic_fetch_xor((ptr), (val), __ATOMIC_SEQ_CST)
#define atomic_fetch_and_explicit(ptr, val, mo) __atomic_fetch_and((ptr), (val), (mo))
#define atomic_fetch_and(ptr, val)              __atomic_fetch_and((ptr), (val), __ATOMIC_SEQ_CST)

#endif
