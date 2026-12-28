#ifdef _WIN32
#ifndef _CRT_RAND_S
#define _CRT_RAND_S
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <direct.h>
#include <io.h>
#include <process.h>
#else
#ifdef __APPLE__
#ifndef _DARWIN_C_SOURCE
#define _DARWIN_C_SOURCE
#endif
#endif
#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 700
#endif
#ifndef _DEFAULT_SOURCE
#define _DEFAULT_SOURCE
#endif
#if defined(__wasi__)
#include <dirent.h>
#include <fcntl.h>
#include <poll.h>
#include <unistd.h>
#define getpid() (1)
extern char **environ;
#else
#include <arpa/inet.h>
#include <dirent.h>
#include <dlfcn.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <poll.h>
#include <pthread.h>
#include <signal.h>
#include <spawn.h>
#include <sys/mman.h>
#ifndef MAP_ANONYMOUS
#define MAP_ANONYMOUS MAP_ANON
#endif
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>
extern char **environ;
#endif
#endif

#include "she_runtime.h"
#if defined(__EMSCRIPTEN__)
#include <emscripten/stack.h>
#include <emscripten.h>
#endif

#include <errno.h>
#include <limits.h>
#if defined(__wasi__)
typedef int jmp_buf[1];
#define setjmp(x) (0)
#else
#include <setjmp.h>
#endif
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

#ifdef _WIN32
typedef SOCKET she_sock_t;
typedef WSAPOLLFD she_pollfd_t;
typedef ULONG she_nfds_t;
#define SHE_INVALID_SOCK INVALID_SOCKET
#define she_poll WSAPoll
#define she_closesocket closesocket
#define she_stat_t struct _stat64
#define she_stat_fn _stat64
#else
typedef int she_sock_t;
typedef struct pollfd she_pollfd_t;
typedef nfds_t she_nfds_t;
#define SHE_INVALID_SOCK (-1)
#define she_poll poll
#define she_closesocket close
#define she_stat_t struct stat
#define she_stat_fn stat
#endif

static void *she_xmalloc(size_t sz) {
    void *p = malloc(sz ? sz : 1);
    if (!p) {
        fprintf(stderr, "Runtime error: out of memory\n");
        exit(1);
    }
    return p;
}

static void *she_xcalloc(size_t n, size_t sz) {
    void *p = calloc(n ? n : 1, sz ? sz : 1);
    if (!p) {
        fprintf(stderr, "Runtime error: out of memory\n");
        exit(1);
    }
    return p;
}

static void *she_xrealloc(void *ptr, size_t sz) {
    void *p = realloc(ptr, sz ? sz : 1);
    if (!p) {
        fprintf(stderr, "Runtime error: out of memory\n");
        exit(1);
    }
    return p;
}

typedef enum GCObjectKind {
    GC_RAW = 0,
    GC_STRING = 1,
} GCObjectKind;

typedef struct GCObject {
    void *ptr;
    size_t size;
    GCObjectKind kind;
    bool marked;
    struct GCObject *next;
} GCObject;

typedef struct GCTableEntry {
    void *key;
    GCObject *val;
} GCTableEntry;

typedef struct GCSlab {
    struct GCSlab *next;
    GCObject items[4096];
} GCSlab;

#define GC_SMALL_BLOCK_SIZE 65536ULL
#define GC_SMALL_MAX_SIZE 256
#define GC_SMALL_CLASSES 9
#define GC_SMALL_BITMAP_WORDS 64
#define GC_SMALL_EMPTY_CACHE_MAX 32

typedef struct GCSmallBlock {
    struct GCSmallBlock *next;
    struct GCSmallBlock *next_avail;
    uint16_t size_class;
    uint16_t slot_size;
    uint16_t capacity;
    uint16_t bump_idx;
    uint16_t free_word;
    uint16_t live_count;
    uint8_t *data;
    uint64_t alloc_bits[GC_SMALL_BITMAP_WORDS];
    uint64_t mark_bits[GC_SMALL_BITMAP_WORDS];
    uint64_t scan_bits[GC_SMALL_BITMAP_WORDS];
} GCSmallBlock;

typedef struct GCMarkItem {
    const uint8_t *ptr;
    size_t size;
} GCMarkItem;

typedef struct GCState {
    GCObject *head;
    GCTableEntry *buckets;
    size_t bucket_cap;
    size_t bucket_used; /* live + tombstones */
    void **global_roots;
    size_t global_count;
    size_t global_cap;
    void *stack_bottom;
    size_t count;
    size_t marked_count;
    size_t next_gc;
    bool collecting;
    GCObject *free_nodes;
    GCSlab *slabs;
    size_t slab_idx;
    uintptr_t min_ptr;
    uintptr_t max_ptr;
    GCSmallBlock *small_blocks;
    GCSmallBlock *small_active[GC_SMALL_CLASSES];
    GCSmallBlock *small_partial[GC_SMALL_CLASSES];
    GCSmallBlock *small_empty;
    size_t small_empty_count;
    GCSmallBlock **small_map;
    size_t small_map_cap;
    size_t small_map_used;
    GCMarkItem *mark_stack;
    size_t mark_stack_len;
    size_t mark_stack_cap;
} GCState;

#define GC_MIN_THRESHOLD 262144

static const uint16_t g_gc_class_sizes[GC_SMALL_CLASSES] = {
    16, 24, 32, 48, 64, 96, 128, 192, 256
};

static GCState g_gc = {
    .head = NULL,
    .buckets = NULL,
    .bucket_cap = 0,
    .bucket_used = 0,
    .global_roots = NULL,
    .global_count = 0,
    .global_cap = 0,
    .stack_bottom = NULL,
    .count = 0,
    .marked_count = 0,
    .next_gc = GC_MIN_THRESHOLD,
    .collecting = false,
    .free_nodes = NULL,
    .slabs = NULL,
    .slab_idx = 4096,
    .min_ptr = UINTPTR_MAX,
    .max_ptr = 0,
    .small_blocks = NULL,
    .small_active = { NULL },
    .small_partial = { NULL },
    .small_empty = NULL,
    .small_empty_count = 0,
    .small_map = NULL,
    .small_map_cap = 0,
    .small_map_used = 0,
    .mark_stack = NULL,
    .mark_stack_len = 0,
    .mark_stack_cap = 0,
};

#ifdef _WIN32
typedef CRITICAL_SECTION she_mutex_t;
typedef CONDITION_VARIABLE she_cond_t;
#define she_mutex_init(m) InitializeCriticalSection(m)
#define she_mutex_destroy(m) DeleteCriticalSection(m)
#define she_cond_init(c) InitializeConditionVariable(c)
#define she_cond_destroy(c) ((void)(c))
static INIT_ONCE g_gc_sync_once = INIT_ONCE_STATIC_INIT;
static CRITICAL_SECTION g_gc_lock;
static CRITICAL_SECTION g_env_lock;
static CONDITION_VARIABLE g_gc_req_cv;
static CONDITION_VARIABLE g_gc_done_cv;

static BOOL CALLBACK she_gc_sync_init_cb(PINIT_ONCE once, PVOID param, PVOID *ctx) {
    (void)once; (void)param; (void)ctx;
    InitializeCriticalSection(&g_gc_lock);
    InitializeCriticalSection(&g_env_lock);
    InitializeConditionVariable(&g_gc_req_cv);
    InitializeConditionVariable(&g_gc_done_cv);
    return TRUE;
}

static inline void she_gc_sync_ensure(void) {
    InitOnceExecuteOnce(&g_gc_sync_once, she_gc_sync_init_cb, NULL, NULL);
}

#define she_mutex_lock(m) EnterCriticalSection(m)
#define she_mutex_unlock(m) LeaveCriticalSection(m)
#define she_cond_signal(c) WakeConditionVariable(c)
#define she_cond_broadcast(c) WakeAllConditionVariable(c)
#define she_cond_wait(c, m) SleepConditionVariableCS((c), (m), INFINITE)
#elif defined(__wasi__)
typedef int pthread_t;
typedef int pthread_mutex_t;
typedef int she_mutex_t;
typedef int she_cond_t;
#define she_mutex_init(m) ((void)(m))
#define she_mutex_destroy(m) ((void)(m))
#define pthread_mutex_init(m, a) ((void)(m), (void)(a), 0)
#define pthread_mutex_destroy(m) ((void)(m), 0)
#define pthread_mutex_lock(m) ((void)(m), 0)
#define pthread_mutex_unlock(m) ((void)(m), 0)
#define she_cond_init(c) ((void)(c))
#define she_cond_destroy(c) ((void)(c))
static she_mutex_t g_gc_lock = 0;
static she_mutex_t g_env_lock = 0;
static she_cond_t g_gc_req_cv = 0;
static she_cond_t g_gc_done_cv = 0;
static inline void she_gc_sync_ensure(void) {}
#define she_mutex_lock(m) ((void)(m))
#define she_mutex_unlock(m) ((void)(m))
#define she_cond_signal(c) ((void)(c))
#define she_cond_broadcast(c) ((void)(c))
#define she_cond_wait(c, m) ((void)(c), (void)(m))
#else
typedef pthread_mutex_t she_mutex_t;
typedef pthread_cond_t she_cond_t;
#define she_mutex_init(m) pthread_mutex_init((m), NULL)
#define she_mutex_destroy(m) pthread_mutex_destroy(m)
#define she_cond_init(c) pthread_cond_init((c), NULL)
#define she_cond_destroy(c) pthread_cond_destroy(c)
static pthread_mutex_t g_gc_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t g_env_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t g_gc_req_cv = PTHREAD_COND_INITIALIZER;
static pthread_cond_t g_gc_done_cv = PTHREAD_COND_INITIALIZER;

static inline void she_gc_sync_ensure(void) {}

#define she_mutex_lock(m) pthread_mutex_lock(m)
#define she_mutex_unlock(m) pthread_mutex_unlock(m)
#define she_cond_signal(c) pthread_cond_signal(c)
#define she_cond_broadcast(c) pthread_cond_broadcast(c)
#define she_cond_wait(c, m) pthread_cond_wait((c), (m))
#endif

static bool g_multithreaded = false;
static volatile int g_active_threads = 1;
static volatile bool g_gc_requested = false;
int32_t she_gc_requested_flag = 0;
static int g_safepoint_parked = 0;
static int g_blocking_threads = 0;
static uint64_t g_gc_epoch = 0;

static void *she_current_stack_bottom(void);
static void she_gc_enter_blocking(void);
static void she_gc_leave_blocking(void);

static inline void gc_lock(void) {
    if (__atomic_load_n(&g_multithreaded, __ATOMIC_ACQUIRE)) {
        she_gc_sync_ensure();
        she_mutex_lock(&g_gc_lock);
    }
}

static inline void gc_unlock(void) {
    if (__atomic_load_n(&g_multithreaded, __ATOMIC_ACQUIRE)) {
        she_mutex_unlock(&g_gc_lock);
    }
}

static int32_t g_she_argc = 0;
static char **g_she_argv = NULL;

/* ---- Cooperative Fiber Scheduler & Wait Queues ---- */

#define SHE_FIBER_STACK_SIZE (256 * 1024)
#define SHE_FREE_STACK_POOL_MAX 32

typedef struct SheClosure {
    void *fn_ptr;
    void *env_ptr;
} SheClosure;

#if defined(__aarch64__) || defined(_M_ARM64)
typedef struct SheFiberCtx {
    uint64_t x19, x20, x21, x22, x23, x24, x25, x26, x27, x28;
    uint64_t fp;
    uint64_t lr;
    uint64_t sp;
    uint64_t d8, d9, d10, d11, d12, d13, d14, d15;
} SheFiberCtx;
#elif (defined(__x86_64__) || defined(_M_X64)) && defined(_WIN32)
typedef struct SheFiberCtx {
    uint64_t rbx, rbp, rdi, rsi, r12, r13, r14, r15;
    uint64_t sp;
    uint64_t rip;
    uint8_t xmm[10 * 16]; /* xmm6..xmm15 */
} SheFiberCtx;
#elif defined(__x86_64__)
typedef struct SheFiberCtx {
    uint64_t rbx, rbp, r12, r13, r14, r15;
    uint64_t sp;
    uint64_t rip;
} SheFiberCtx;
#elif defined(__wasm__) || defined(__EMSCRIPTEN__) || defined(__wasi__)
typedef struct SheFiberCtx {
    uintptr_t sp;
    uint64_t rip;
} SheFiberCtx;
#else
#error "she fiber scheduler currently supports arm64, x86_64, and wasm32"
#endif

typedef enum SheFiberState {
    FIBER_READY = 0,
    FIBER_RUNNING = 1,
    FIBER_BLOCKED = 2,
    FIBER_DONE = 3,
} SheFiberState;

typedef struct SheSchedState SheSchedState;

typedef struct SheFiber {
    int64_t id;
    SheFiberState state;
    SheFiberCtx ctx;
    void *stack_base;
    void *stack_top;
    SheClosure *closure;
    int64_t sleep_until_ms;
    she_sock_t wait_fd;
    short wait_events;
    SheSchedState *owner_sched;
    struct SheFiber *next_sched; /* ready, sleep, io, done, or waitq list */
    struct SheFiber *prev_all;   /* doubly-linked all fibers list */
    struct SheFiber *next_all;   /* all fibers list */
    struct SheFiber *join_head;
    struct SheFiber *join_tail;
} SheFiber;

typedef struct SheWaitQ {
    she_mutex_t mu;
    SheFiber *head;
    SheFiber *tail;
    struct SheWaitQ *next;
} SheWaitQ;

static SheWaitQ *g_waitqs = NULL;

struct SheSchedState {
    bool initialized;
    SheFiber main_fiber;
    SheFiber *current;
    SheFiber *all_head;
    SheFiber *done_head;
    SheFiber *ready_head;
    SheFiber *ready_tail;
    she_mutex_t remote_mu;
    she_cond_t remote_cv;
    SheFiber *remote_ready_head;
    SheFiber *remote_ready_tail;
    SheFiber *sleep_head;
    SheFiber *io_head;
    SheFiber **by_id;
    size_t by_id_cap;
    int64_t next_id;
    size_t live_count;
    void *free_stacks[SHE_FREE_STACK_POOL_MAX];
    int free_stack_count;
};

static _Thread_local SheSchedState g_sched = {0};

#ifdef __APPLE__
#define SHE_ASM_SYM(name) "_" #name
#else
#define SHE_ASM_SYM(name) #name
#endif

void she_ctx_switch(SheFiberCtx *from, SheFiberCtx *to);

#if defined(__wasm__) || defined(__EMSCRIPTEN__) || defined(__wasi__)
void she_ctx_switch(SheFiberCtx *from, SheFiberCtx *to) {
    (void)from;
    (void)to;
}
#elif defined(__aarch64__) || defined(_M_ARM64)
__asm__(
    ".text\n"
    ".align 2\n"
    ".globl " SHE_ASM_SYM(she_ctx_switch) "\n"
    SHE_ASM_SYM(she_ctx_switch) ":\n"
    "  stp x19, x20, [x0, #0]\n"
    "  stp x21, x22, [x0, #16]\n"
    "  stp x23, x24, [x0, #32]\n"
    "  stp x25, x26, [x0, #48]\n"
    "  stp x27, x28, [x0, #64]\n"
    "  stp x29, x30, [x0, #80]\n"
    "  mov x2, sp\n"
    "  str x2, [x0, #96]\n"
    "  stp d8, d9, [x0, #104]\n"
    "  stp d10, d11, [x0, #120]\n"
    "  stp d12, d13, [x0, #136]\n"
    "  stp d14, d15, [x0, #152]\n"
    "  ldp x19, x20, [x1, #0]\n"
    "  ldp x21, x22, [x1, #16]\n"
    "  ldp x23, x24, [x1, #32]\n"
    "  ldp x25, x26, [x1, #48]\n"
    "  ldp x27, x28, [x1, #64]\n"
    "  ldp x29, x30, [x1, #80]\n"
    "  ldr x2, [x1, #96]\n"
    "  mov sp, x2\n"
    "  ldp d8, d9, [x1, #104]\n"
    "  ldp d10, d11, [x1, #120]\n"
    "  ldp d12, d13, [x1, #136]\n"
    "  ldp d14, d15, [x1, #152]\n"
    "  ret\n"
);
#elif (defined(__x86_64__) || defined(_M_X64)) && defined(_WIN32)
__asm__(
    ".text\n"
    ".globl " SHE_ASM_SYM(she_ctx_switch) "\n"
    SHE_ASM_SYM(she_ctx_switch) ":\n"
    "  movq %rbx, 0(%rcx)\n"
    "  movq %rbp, 8(%rcx)\n"
    "  movq %rdi, 16(%rcx)\n"
    "  movq %rsi, 24(%rcx)\n"
    "  movq %r12, 32(%rcx)\n"
    "  movq %r13, 40(%rcx)\n"
    "  movq %r14, 48(%rcx)\n"
    "  movq %r15, 56(%rcx)\n"
    "  leaq 8(%rsp), %rax\n"
    "  movq %rax, 64(%rcx)\n"
    "  movq (%rsp), %rax\n"
    "  movq %rax, 72(%rcx)\n"
    "  movups %xmm6, 80(%rcx)\n"
    "  movups %xmm7, 96(%rcx)\n"
    "  movups %xmm8, 112(%rcx)\n"
    "  movups %xmm9, 128(%rcx)\n"
    "  movups %xmm10, 144(%rcx)\n"
    "  movups %xmm11, 160(%rcx)\n"
    "  movups %xmm12, 176(%rcx)\n"
    "  movups %xmm13, 192(%rcx)\n"
    "  movups %xmm14, 208(%rcx)\n"
    "  movups %xmm15, 224(%rcx)\n"
    "  movq 0(%rdx), %rbx\n"
    "  movq 8(%rdx), %rbp\n"
    "  movq 16(%rdx), %rdi\n"
    "  movq 24(%rdx), %rsi\n"
    "  movq 32(%rdx), %r12\n"
    "  movq 40(%rdx), %r13\n"
    "  movq 48(%rdx), %r14\n"
    "  movq 56(%rdx), %r15\n"
    "  movups 80(%rdx), %xmm6\n"
    "  movups 96(%rdx), %xmm7\n"
    "  movups 112(%rdx), %xmm8\n"
    "  movups 128(%rdx), %xmm9\n"
    "  movups 144(%rdx), %xmm10\n"
    "  movups 160(%rdx), %xmm11\n"
    "  movups 176(%rdx), %xmm12\n"
    "  movups 192(%rdx), %xmm13\n"
    "  movups 208(%rdx), %xmm14\n"
    "  movups 224(%rdx), %xmm15\n"
    "  movq 64(%rdx), %rsp\n"
    "  jmp *72(%rdx)\n"
);
#elif defined(__x86_64__)
__asm__(
    ".text\n"
    ".globl " SHE_ASM_SYM(she_ctx_switch) "\n"
    SHE_ASM_SYM(she_ctx_switch) ":\n"
    "  movq %rbx, 0(%rdi)\n"
    "  movq %rbp, 8(%rdi)\n"
    "  movq %r12, 16(%rdi)\n"
    "  movq %r13, 24(%rdi)\n"
    "  movq %r14, 32(%rdi)\n"
    "  movq %r15, 40(%rdi)\n"
    "  leaq 8(%rsp), %rax\n"
    "  movq %rax, 48(%rdi)\n"
    "  movq (%rsp), %rax\n"
    "  movq %rax, 56(%rdi)\n"
    "  movq 0(%rsi), %rbx\n"
    "  movq 8(%rsi), %rbp\n"
    "  movq 16(%rsi), %r12\n"
    "  movq 24(%rsi), %r13\n"
    "  movq 32(%rsi), %r14\n"
    "  movq 40(%rsi), %r15\n"
    "  movq 48(%rsi), %rsp\n"
    "  jmp *56(%rsi)\n"
);
#endif

static int64_t sched_now_ms(void) {
#ifdef _WIN32
    return (int64_t)GetTickCount64();
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000LL + (int64_t)(ts.tv_nsec / 1000000LL);
#endif
}

static void sched_init_if_needed(void) {
    if (g_sched.initialized) {
        return;
    }
    g_sched.initialized = true;
    she_mutex_init(&g_sched.remote_mu);
    she_cond_init(&g_sched.remote_cv);
    g_sched.remote_ready_head = NULL;
    g_sched.remote_ready_tail = NULL;
    g_sched.done_head = NULL;
    memset(&g_sched.main_fiber, 0, sizeof(SheFiber));
    g_sched.main_fiber.id = 0;
    g_sched.main_fiber.state = FIBER_RUNNING;
    g_sched.main_fiber.stack_top = she_current_stack_bottom();
    g_sched.main_fiber.owner_sched = &g_sched;
    g_sched.current = &g_sched.main_fiber;
    g_sched.all_head = &g_sched.main_fiber;
    g_sched.next_id = 1;
    g_sched.live_count = 1;
}

static void she_fiber_free_stack(void *stack_base);

static void sched_reclaim_done_stacks(void) {
    SheFiber **prev = &g_sched.done_head;
    SheFiber *f = g_sched.done_head;
    while (f != NULL) {
        SheFiber *next_done = f->next_sched;
        if (f != g_sched.current) {
            *prev = next_done;
            f->next_sched = NULL;
            if (f->stack_base != NULL) {
                if (g_sched.free_stack_count < SHE_FREE_STACK_POOL_MAX) {
                    g_sched.free_stacks[g_sched.free_stack_count++] = f->stack_base;
                } else {
                    she_fiber_free_stack(f->stack_base);
                }
                f->stack_base = NULL;
                f->stack_top = NULL;
            }
            if (f->id > 0 && (size_t)f->id < g_sched.by_id_cap && g_sched.by_id[f->id] == f) {
                g_sched.by_id[f->id] = NULL;
            }
            if (f->prev_all != NULL) {
                f->prev_all->next_all = f->next_all;
            } else if (g_sched.all_head == f) {
                g_sched.all_head = f->next_all;
            }
            if (f->next_all != NULL) {
                f->next_all->prev_all = f->prev_all;
            }
            if (f != &g_sched.main_fiber) {
                free(f);
            }
        } else {
            prev = &f->next_sched;
        }
        f = next_done;
    }
    if (g_sched.live_count <= 1 && g_sched.done_head == NULL) {
        g_sched.next_id = 1;
    }
}

static void sched_push_ready(SheFiber *f) {
    f->state = FIBER_READY;
    f->next_sched = NULL;
    if (g_sched.ready_tail != NULL) {
        g_sched.ready_tail->next_sched = f;
    } else {
        g_sched.ready_head = f;
    }
    g_sched.ready_tail = f;
}

static void sched_push_ready_owner(SheFiber *f) {
    SheSchedState *owner = f->owner_sched;
    if (owner == NULL || owner == &g_sched) {
        sched_push_ready(f);
        return;
    }
    she_mutex_lock(&owner->remote_mu);
    f->state = FIBER_READY;
    f->next_sched = NULL;
    if (owner->remote_ready_tail != NULL) {
        owner->remote_ready_tail->next_sched = f;
    } else {
        owner->remote_ready_head = f;
    }
    owner->remote_ready_tail = f;
    she_cond_signal(&owner->remote_cv);
    she_mutex_unlock(&owner->remote_mu);
}

static void sched_drain_remote(void) {
    if (!g_sched.initialized) {
        return;
    }
    she_mutex_lock(&g_sched.remote_mu);
    SheFiber *rh = g_sched.remote_ready_head;
    SheFiber *rt = g_sched.remote_ready_tail;
    g_sched.remote_ready_head = NULL;
    g_sched.remote_ready_tail = NULL;
    she_mutex_unlock(&g_sched.remote_mu);
    if (rh != NULL) {
        if (g_sched.ready_tail != NULL) {
            g_sched.ready_tail->next_sched = rh;
        } else {
            g_sched.ready_head = rh;
        }
        g_sched.ready_tail = rt;
    }
}

static SheFiber *sched_pop_ready(void) {
    sched_drain_remote();
    SheFiber *f = g_sched.ready_head;
    if (f == NULL) {
        return NULL;
    }
    g_sched.ready_head = f->next_sched;
    if (g_sched.ready_head == NULL) {
        g_sched.ready_tail = NULL;
    }
    f->next_sched = NULL;
    return f;
}

static void sched_wake_sleepers(int64_t now) {
    SheFiber **prev = &g_sched.sleep_head;
    SheFiber *cur = g_sched.sleep_head;
    while (cur != NULL) {
        SheFiber *next = cur->next_sched;
        if (cur->sleep_until_ms <= now) {
            *prev = next;
            cur->next_sched = NULL;
            sched_push_ready(cur);
        } else {
            prev = &cur->next_sched;
        }
        cur = next;
    }
}

static void sched_wake_io(int timeout_ms) {
    if (g_sched.io_head == NULL) {
        return;
    }
    size_t count = 0;
    SheFiber *f = g_sched.io_head;
    while (f != NULL) {
        count++;
        f = f->next_sched;
    }
    she_pollfd_t stack_fds[64];
    she_pollfd_t *pfds = count <= 64 ? stack_fds : (she_pollfd_t *)she_xmalloc(count * sizeof(she_pollfd_t));
    size_t idx = 0;
    f = g_sched.io_head;
    while (f != NULL) {
        pfds[idx].fd = f->wait_fd;
        pfds[idx].events = f->wait_events;
        pfds[idx].revents = 0;
        idx++;
        f = f->next_sched;
    }
    int poll_timeout = timeout_ms;
    bool has_other_threads = (__atomic_load_n(&g_active_threads, __ATOMIC_ACQUIRE) > 1);
    if (has_other_threads && (poll_timeout < 0 || poll_timeout > 50)) {
        poll_timeout = 50;
    }
    she_gc_enter_blocking();
    int rc = she_poll(pfds, (she_nfds_t)count, poll_timeout);
    she_gc_leave_blocking();
    if (rc >= 0) {
        SheFiber **prev = &g_sched.io_head;
        SheFiber *cur = g_sched.io_head;
        idx = 0;
        while (cur != NULL) {
            SheFiber *next = cur->next_sched;
            bool closed = false;
#if !defined(__wasi__)
            if (pfds[idx].revents == 0 && rc == 0 && has_other_threads) {
                int stype = 0;
                socklen_t slen = sizeof(stype);
                if (getsockopt(pfds[idx].fd, SOL_SOCKET, SO_TYPE, (char *)&stype, &slen) != 0) {
                    closed = true;
                }
            }
#endif
            if (pfds[idx].revents != 0 || closed) {
                *prev = next;
                cur->next_sched = NULL;
                cur->wait_fd = SHE_INVALID_SOCK;
                cur->wait_events = 0;
                sched_push_ready(cur);
            } else {
                prev = &cur->next_sched;
            }
            idx++;
            cur = next;
        }
    }
    if (pfds != stack_fds) {
        free(pfds);
    }
}

static void sched_run_next(void) {
    SheFiber *prev = g_sched.current;
    for (;;) {
        sched_wake_sleepers(sched_now_ms());
        sched_wake_io(0);
        SheFiber *next = sched_pop_ready();
        if (next != NULL) {
            if (next == prev) {
                prev->state = FIBER_RUNNING;
                return;
            }
            next->state = FIBER_RUNNING;
            g_sched.current = next;
            she_ctx_switch(&prev->ctx, &next->ctx);
            sched_reclaim_done_stacks();
            return;
        }
        if (g_sched.sleep_head != NULL || g_sched.io_head != NULL) {
            int timeout_ms = -1;
            if (g_sched.sleep_head != NULL) {
                int64_t now = sched_now_ms();
                int64_t earliest = g_sched.sleep_head->sleep_until_ms;
                SheFiber *s = g_sched.sleep_head->next_sched;
                while (s != NULL) {
                    if (s->sleep_until_ms < earliest) {
                        earliest = s->sleep_until_ms;
                    }
                    s = s->next_sched;
                }
                int64_t diff = earliest - now;
                timeout_ms = diff > INT_MAX ? INT_MAX : (diff > 0 ? (int)diff : 0);
            }
            if (g_sched.io_head != NULL) {
                sched_wake_io(timeout_ms);
            } else if (timeout_ms > 0) {
                she_gc_enter_blocking();
#ifdef _WIN32
                Sleep((DWORD)timeout_ms);
#else
                struct timespec ts;
                ts.tv_sec = timeout_ms / 1000;
                ts.tv_nsec = (timeout_ms % 1000) * 1000000L;
                nanosleep(&ts, NULL);
#endif
                she_gc_leave_blocking();
            }
            continue;
        }
        if (prev->state == FIBER_RUNNING) {
            return;
        }
        if (__atomic_load_n(&g_multithreaded, __ATOMIC_ACQUIRE)) {
            she_gc_enter_blocking();
            she_mutex_lock(&g_sched.remote_mu);
            while (g_sched.remote_ready_head == NULL && __atomic_load_n(&g_active_threads, __ATOMIC_ACQUIRE) > 1) {
                she_cond_wait(&g_sched.remote_cv, &g_sched.remote_mu);
            }
            bool has_remote = (g_sched.remote_ready_head != NULL);
            she_mutex_unlock(&g_sched.remote_mu);
            she_gc_leave_blocking();
            if (has_remote) {
                continue;
            }
        }
        fprintf(stderr, "runtime error: deadlock (all fibers blocked)\n");
        exit(1);
    }
}

static void she_fiber_finish_current(void) {
    SheFiber *f = g_sched.current;
    f->state = FIBER_DONE;
    f->closure = NULL;
    if (g_sched.live_count > 0) {
        g_sched.live_count--;
    }
    SheFiber *w = f->join_head;
    while (w != NULL) {
        SheFiber *next = w->next_sched;
        w->next_sched = NULL;
        sched_push_ready(w);
        w = next;
    }
    f->join_head = NULL;
    f->join_tail = NULL;
    f->next_sched = g_sched.done_head;
    g_sched.done_head = f;
    sched_run_next();
}

static void she_fiber_trampoline(void) {
    SheFiber *f = g_sched.current;
    SheClosure *c = f->closure;
    if (c && c->fn_ptr) {
        void (*fn)(void *) = (void (*)(void *))c->fn_ptr;
        fn(c->env_ptr);
    }
    she_fiber_finish_current();
}

static size_t she_fiber_guard_size(void) {
#ifdef _WIN32
    SYSTEM_INFO si;
    GetSystemInfo(&si);
    return (size_t)si.dwPageSize;
#else
    long ps = sysconf(_SC_PAGESIZE);
    return ps > 0 ? (size_t)ps : 4096;
#endif
}

static void *she_fiber_alloc_stack(void) {
    size_t guard = she_fiber_guard_size();
    size_t total = guard + SHE_FIBER_STACK_SIZE;
#ifdef _WIN32
    char *mem = (char *)VirtualAlloc(NULL, total, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (!mem) {
        fprintf(stderr, "she runtime: out of memory allocating fiber stack\n");
        abort();
    }
    DWORD old_prot = 0;
    VirtualProtect(mem, guard, PAGE_NOACCESS, &old_prot);
    return mem + guard;
#elif defined(__wasi__)
    char *mem = (char *)malloc(total);
    if (!mem) {
        fprintf(stderr, "she runtime: out of memory allocating fiber stack\n");
        abort();
    }
    return mem + guard;
#else
    char *mem = (char *)mmap(NULL, total, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (mem == MAP_FAILED) {
        fprintf(stderr, "she runtime: out of memory allocating fiber stack\n");
        abort();
    }
    mprotect(mem, guard, PROT_NONE);
    return mem + guard;
#endif
}

static void she_fiber_free_stack(void *stack_base) {
    if (!stack_base) return;
    size_t guard = she_fiber_guard_size();
    char *mem = (char *)stack_base - guard;
#ifdef _WIN32
    VirtualFree(mem, 0, MEM_RELEASE);
#elif defined(__wasi__)
    free(mem);
#else
    munmap(mem, guard + SHE_FIBER_STACK_SIZE);
#endif
}

int64_t she_fiber_spawn(void *closure_ptr) {
    sched_init_if_needed();
    sched_reclaim_done_stacks();

    SheFiber *f = (SheFiber *)she_xcalloc(1, sizeof(SheFiber));
    int64_t id = g_sched.next_id++;
    if ((size_t)id >= g_sched.by_id_cap) {
        size_t old_cap = g_sched.by_id_cap;
        size_t new_cap = old_cap == 0 ? 64 : old_cap * 2;
        while ((size_t)id >= new_cap) {
            new_cap *= 2;
        }
        g_sched.by_id = (SheFiber **)she_xrealloc(g_sched.by_id, new_cap * sizeof(SheFiber *));
        memset(g_sched.by_id + old_cap, 0, (new_cap - old_cap) * sizeof(SheFiber *));
        g_sched.by_id_cap = new_cap;
    }
    g_sched.by_id[id] = f;

    void *stack_base = NULL;
    if (g_sched.free_stack_count > 0) {
        stack_base = g_sched.free_stacks[--g_sched.free_stack_count];
    } else {
        stack_base = she_fiber_alloc_stack();
    }
    uintptr_t sp_top = ((uintptr_t)stack_base + SHE_FIBER_STACK_SIZE) & ~(uintptr_t)15;

    f->id = id;
    f->state = FIBER_READY;
    f->stack_base = stack_base;
    f->stack_top = (void *)sp_top;
    f->closure = (SheClosure *)closure_ptr;
    f->wait_fd = SHE_INVALID_SOCK;
    f->owner_sched = &g_sched;
#if defined(__aarch64__) || defined(_M_ARM64)
    f->ctx.sp = (uint64_t)sp_top;
    f->ctx.lr = (uint64_t)(uintptr_t)she_fiber_trampoline;
#else
    f->ctx.sp = (uint64_t)(sp_top - 8);
    f->ctx.rip = (uint64_t)(uintptr_t)she_fiber_trampoline;
#endif
    f->prev_all = NULL;
    f->next_all = g_sched.all_head;
    if (g_sched.all_head != NULL) {
        g_sched.all_head->prev_all = f;
    }
    g_sched.all_head = f;
    g_sched.live_count++;

    sched_push_ready(f);
    return id;
}

void she_fiber_join(int64_t handle) {
    sched_init_if_needed();
    if (handle <= 0 || (size_t)handle >= g_sched.by_id_cap) {
        return;
    }
    SheFiber *target = g_sched.by_id[handle];
    if (!target || target->state == FIBER_DONE) {
        return;
    }
    SheFiber *cur = g_sched.current;
    if (cur == target) {
        return;
    }
    cur->state = FIBER_BLOCKED;
    cur->next_sched = NULL;
    if (target->join_tail != NULL) {
        target->join_tail->next_sched = cur;
    } else {
        target->join_head = cur;
    }
    target->join_tail = cur;
    sched_run_next();
}

void she_fiber_yield(void) {
    sched_init_if_needed();
    sched_drain_remote();
    if (g_sched.ready_head == NULL && g_sched.sleep_head == NULL && g_sched.io_head == NULL) {
        return;
    }
    sched_wake_sleepers(sched_now_ms());
    sched_wake_io(0);
    if (g_sched.ready_head == NULL) {
        return;
    }
    SheFiber *cur = g_sched.current;
    sched_push_ready(cur);
    sched_run_next();
}

int64_t she_fiber_current_id(void) {
    sched_init_if_needed();
    return g_sched.current ? g_sched.current->id : 0;
}

int64_t she_waitq_new(void) {
    sched_init_if_needed();
    SheWaitQ *wq = (SheWaitQ *)she_xcalloc(1, sizeof(SheWaitQ));
    she_mutex_init(&wq->mu);
    gc_lock();
    wq->next = g_waitqs;
    g_waitqs = wq;
    gc_unlock();
    return (int64_t)(intptr_t)wq;
}

void she_waitq_wait(int64_t wq_handle) {
    sched_init_if_needed();
    SheWaitQ *wq = (SheWaitQ *)(intptr_t)wq_handle;
    if (!wq) {
        return;
    }
    SheFiber *cur = g_sched.current;
    she_mutex_lock(&wq->mu);
    cur->state = FIBER_BLOCKED;
    cur->next_sched = NULL;
    if (wq->tail != NULL) {
        wq->tail->next_sched = cur;
    } else {
        wq->head = cur;
    }
    wq->tail = cur;
    she_mutex_unlock(&wq->mu);
    sched_run_next();
}

void she_waitq_wake_one(int64_t wq_handle) {
    SheWaitQ *wq = (SheWaitQ *)(intptr_t)wq_handle;
    if (!wq) {
        return;
    }
    she_mutex_lock(&wq->mu);
    SheFiber *f = wq->head;
    if (f != NULL) {
        wq->head = f->next_sched;
        if (wq->head == NULL) {
            wq->tail = NULL;
        }
        f->next_sched = NULL;
    }
    she_mutex_unlock(&wq->mu);
    if (f != NULL) {
        sched_push_ready_owner(f);
    }
}

void she_waitq_wake_all(int64_t wq_handle) {
    SheWaitQ *wq = (SheWaitQ *)(intptr_t)wq_handle;
    if (!wq) {
        return;
    }
    she_mutex_lock(&wq->mu);
    SheFiber *f = wq->head;
    wq->head = NULL;
    wq->tail = NULL;
    she_mutex_unlock(&wq->mu);
    while (f != NULL) {
        SheFiber *next = f->next_sched;
        f->next_sched = NULL;
        sched_push_ready_owner(f);
        f = next;
    }
}

static size_t gc_hash_ptr(void *p) {
    uint64_t x = (uint64_t)(uintptr_t)p;
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return (size_t)x;
}

static void gc_table_rehash(size_t new_cap) {
    GCTableEntry *old_buckets = g_gc.buckets;
    size_t old_cap = g_gc.bucket_cap;

    g_gc.buckets = (GCTableEntry *)she_xcalloc(new_cap, sizeof(GCTableEntry));
    g_gc.bucket_cap = new_cap;
    g_gc.bucket_used = 0;

    for (size_t i = 0; i < old_cap; i++) {
        void *k = old_buckets[i].key;
        if (k != NULL) {
            size_t idx = gc_hash_ptr(k) & (new_cap - 1);
            while (g_gc.buckets[idx].key != NULL) {
                idx = (idx + 1) & (new_cap - 1);
            }
            g_gc.buckets[idx].key = k;
            g_gc.buckets[idx].val = old_buckets[i].val;
            g_gc.bucket_used++;
        }
    }
    free(old_buckets);
}

static void gc_table_insert(void *ptr, GCObject *obj) {
    if (g_gc.bucket_cap == 0) {
        gc_table_rehash(16384);
    } else if ((g_gc.bucket_used + 1) * 2 >= g_gc.bucket_cap) {
        size_t new_cap = g_gc.bucket_cap * 2;
        gc_table_rehash(new_cap);
    }
    size_t mask = g_gc.bucket_cap - 1;
    size_t idx = gc_hash_ptr(ptr) & mask;
    for (;;) {
        void *k = g_gc.buckets[idx].key;
        if (k == NULL) {
            g_gc.bucket_used++;
            g_gc.buckets[idx].key = ptr;
            g_gc.buckets[idx].val = obj;
            return;
        }
        if (k == ptr) {
            g_gc.buckets[idx].val = obj;
            return;
        }
        idx = (idx + 1) & mask;
    }
}

static GCObject *gc_table_find(void *ptr) {
    if (g_gc.bucket_cap == 0 || ptr == NULL) {
        return NULL;
    }
    size_t mask = g_gc.bucket_cap - 1;
    size_t idx = gc_hash_ptr(ptr) & mask;
    for (;;) {
        void *k = g_gc.buckets[idx].key;
        if (k == NULL) {
            return NULL;
        }
        if (k == ptr) {
            return g_gc.buckets[idx].val;
        }
        idx = (idx + 1) & mask;
    }
}

static void gc_table_erase(void *ptr) {
    if (g_gc.bucket_cap == 0 || ptr == NULL) {
        return;
    }
    size_t mask = g_gc.bucket_cap - 1;
    size_t idx = gc_hash_ptr(ptr) & mask;
    for (;;) {
        void *k = g_gc.buckets[idx].key;
        if (k == NULL) {
            return;
        }
        if (k == ptr) {
            /* Backward-shift deletion: zero tombstones */
            size_t hole = idx;
            size_t next = (hole + 1) & mask;
            for (;;) {
                void *nk = g_gc.buckets[next].key;
                if (nk == NULL) {
                    g_gc.buckets[hole].key = NULL;
                    g_gc.buckets[hole].val = NULL;
                    g_gc.bucket_used--;
                    return;
                }
                size_t ideal = gc_hash_ptr(nk) & mask;
                if (((next - ideal) & mask) >= ((next - hole) & mask)) {
                    g_gc.buckets[hole] = g_gc.buckets[next];
                    hole = next;
                }
                next = (next + 1) & mask;
            }
        }
        idx = (idx + 1) & mask;
    }
}

static void gc_mark_push(const uint8_t *ptr, size_t size) {
    if (size < sizeof(void *) || ptr == NULL) {
        return;
    }
    if (g_gc.mark_stack_len >= g_gc.mark_stack_cap) {
        size_t new_cap = g_gc.mark_stack_cap == 0 ? 4096 : g_gc.mark_stack_cap * 2;
        g_gc.mark_stack = (GCMarkItem *)she_xrealloc(g_gc.mark_stack, new_cap * sizeof(GCMarkItem));
        g_gc.mark_stack_cap = new_cap;
    }
    g_gc.mark_stack[g_gc.mark_stack_len].ptr = ptr;
    g_gc.mark_stack[g_gc.mark_stack_len].size = size;
    g_gc.mark_stack_len++;
}

static inline size_t gc_small_map_hash(uintptr_t blk_addr) {
    return (size_t)((blk_addr >> 16) * 0x9e3779b97f4a7c15ULL);
}

static void gc_small_map_rehash(size_t new_cap) {
    GCSmallBlock **old_map = g_gc.small_map;
    size_t old_cap = g_gc.small_map_cap;
    g_gc.small_map = (GCSmallBlock **)she_xcalloc(new_cap, sizeof(GCSmallBlock *));
    g_gc.small_map_cap = new_cap;
    g_gc.small_map_used = 0;
    size_t mask = new_cap - 1;
    for (size_t i = 0; i < old_cap; i++) {
        GCSmallBlock *b = old_map[i];
        if (b != NULL) {
            size_t idx = gc_small_map_hash((uintptr_t)b) & mask;
            while (g_gc.small_map[idx] != NULL) {
                idx = (idx + 1) & mask;
            }
            g_gc.small_map[idx] = b;
            g_gc.small_map_used++;
        }
    }
    free(old_map);
}

static void gc_small_map_insert(GCSmallBlock *blk) {
    if (g_gc.small_map_cap == 0) {
        gc_small_map_rehash(256);
    } else if ((g_gc.small_map_used + 1) * 2 >= g_gc.small_map_cap) {
        gc_small_map_rehash(g_gc.small_map_cap * 2);
    }
    size_t mask = g_gc.small_map_cap - 1;
    size_t idx = gc_small_map_hash((uintptr_t)blk) & mask;
    while (g_gc.small_map[idx] != NULL) {
        if (g_gc.small_map[idx] == blk) {
            return;
        }
        idx = (idx + 1) & mask;
    }
    g_gc.small_map[idx] = blk;
    g_gc.small_map_used++;
}

static void gc_small_map_erase(GCSmallBlock *blk) {
    if (g_gc.small_map_cap == 0 || blk == NULL) {
        return;
    }
    size_t mask = g_gc.small_map_cap - 1;
    size_t idx = gc_small_map_hash((uintptr_t)blk) & mask;
    for (;;) {
        GCSmallBlock *k = g_gc.small_map[idx];
        if (k == NULL) {
            return;
        }
        if (k == blk) {
            size_t hole = idx;
            size_t next = (hole + 1) & mask;
            for (;;) {
                GCSmallBlock *nk = g_gc.small_map[next];
                if (nk == NULL) {
                    g_gc.small_map[hole] = NULL;
                    g_gc.small_map_used--;
                    return;
                }
                size_t ideal = gc_small_map_hash((uintptr_t)nk) & mask;
                if (((next - ideal) & mask) >= ((next - hole) & mask)) {
                    g_gc.small_map[hole] = nk;
                    hole = next;
                }
                next = (next + 1) & mask;
            }
        }
        idx = (idx + 1) & mask;
    }
}

static inline GCSmallBlock *gc_small_block_find(void *p) {
    if (g_gc.small_map_cap == 0) {
        return NULL;
    }
    uintptr_t b = (uintptr_t)p & ~(GC_SMALL_BLOCK_SIZE - 1);
    size_t mask = g_gc.small_map_cap - 1;
    size_t idx = gc_small_map_hash(b) & mask;
    for (;;) {
        GCSmallBlock *k = g_gc.small_map[idx];
        if (k == NULL) {
            return NULL;
        }
        if ((uintptr_t)k == b) {
            return k;
        }
        idx = (idx + 1) & mask;
    }
}

static GCSmallBlock *gc_alloc_block_64k(void) {
    void *raw = NULL;
#ifdef _WIN32
    raw = _aligned_malloc((size_t)GC_SMALL_BLOCK_SIZE, (size_t)GC_SMALL_BLOCK_SIZE);
#else
    if (posix_memalign(&raw, (size_t)GC_SMALL_BLOCK_SIZE, (size_t)GC_SMALL_BLOCK_SIZE) != 0) {
        raw = NULL;
    }
#endif
    if (!raw) {
        fprintf(stderr, "Runtime error: out of memory in gc_alloc_block_64k\n");
        exit(1);
    }
    return (GCSmallBlock *)raw;
}

static void gc_free_block_64k(GCSmallBlock *blk) {
#ifdef _WIN32
    _aligned_free(blk);
#else
    free(blk);
#endif
}

static inline int gc_size_to_class(size_t size) {
    if (size <= 16) return 0;
    if (size <= 24) return 1;
    if (size <= 32) return 2;
    if (size <= 48) return 3;
    if (size <= 64) return 4;
    if (size <= 96) return 5;
    if (size <= 128) return 6;
    if (size <= 192) return 7;
    return 8;
}

static void gc_init_small_block(GCSmallBlock *blk, int cls) {
    uint16_t slot_size = g_gc_class_sizes[cls];
    size_t hdr_size = (sizeof(GCSmallBlock) + 15u) & ~(size_t)15u;
    uint8_t *data = (uint8_t *)blk + hdr_size;
    size_t avail = (size_t)GC_SMALL_BLOCK_SIZE - hdr_size;
    uint16_t cap = (uint16_t)(avail / slot_size);
    if (cap > GC_SMALL_BITMAP_WORDS * 64) {
        cap = GC_SMALL_BITMAP_WORDS * 64;
    }
    blk->next_avail = NULL;
    blk->size_class = (uint16_t)cls;
    blk->slot_size = slot_size;
    blk->capacity = cap;
    blk->bump_idx = 0;
    blk->free_word = 0;
    blk->live_count = 0;
    blk->data = data;
    size_t words = ((size_t)cap + 63u) >> 6;
    memset(blk->alloc_bits, 0, words * sizeof(uint64_t));
    memset(blk->mark_bits, 0, words * sizeof(uint64_t));
    memset(blk->scan_bits, 0, words * sizeof(uint64_t));
}

static inline int gc_ctz64(uint64_t v) {
#if defined(__clang__) || defined(__GNUC__)
    return __builtin_ctzll(v);
#else
    int c = 0;
    while ((v & 1ULL) == 0) {
        v >>= 1;
        c++;
    }
    return c;
#endif
}

static inline int gc_popcount64(uint64_t v) {
#if defined(__clang__) || defined(__GNUC__)
    return __builtin_popcountll(v);
#else
    int c = 0;
    while (v) {
        v &= v - 1;
        c++;
    }
    return c;
#endif
}

#if defined(__clang__) || defined(__GNUC__)
__attribute__((noinline))
#endif
static void *gc_small_alloc_slow(int cls, bool scan) {
    gc_lock();
    for (;;) {
        GCSmallBlock *blk = g_gc.small_active[cls];
        if (blk == NULL) {
            blk = g_gc.small_partial[cls];
            if (blk != NULL) {
                g_gc.small_partial[cls] = blk->next_avail;
                blk->next_avail = NULL;
                g_gc.small_active[cls] = blk;
            } else {
                if (g_gc.small_empty != NULL) {
                    blk = g_gc.small_empty;
                    g_gc.small_empty = blk->next_avail;
                    g_gc.small_empty_count--;
                    gc_init_small_block(blk, cls);
                } else {
                    blk = gc_alloc_block_64k();
                    gc_init_small_block(blk, cls);
                    blk->next = g_gc.small_blocks;
                    g_gc.small_blocks = blk;
                    gc_small_map_insert(blk);
                    uintptr_t lo = (uintptr_t)blk->data;
                    uintptr_t hi = lo + (uintptr_t)blk->capacity * blk->slot_size;
                    if (lo < g_gc.min_ptr) g_gc.min_ptr = lo;
                    if (hi > g_gc.max_ptr) g_gc.max_ptr = hi;
                }
                g_gc.small_active[cls] = blk;
            }
        }
        if (blk->bump_idx < blk->capacity) {
            uint16_t idx = blk->bump_idx++;
            size_t w = idx >> 6;
            uint64_t bit = 1ULL << (idx & 63);
            blk->alloc_bits[w] |= bit;
            if (scan) {
                blk->scan_bits[w] |= bit;
            } else {
                blk->scan_bits[w] &= ~bit;
            }
            blk->live_count++;
            __atomic_fetch_add(&g_gc.count, 1, __ATOMIC_RELAXED);
            void *ptr = blk->data + (size_t)idx * blk->slot_size;
            if (scan) {
                memset(ptr, 0, blk->slot_size);
            }
            gc_unlock();
            return ptr;
        }
        if (blk->live_count < blk->capacity) {
            size_t words = ((size_t)blk->capacity + 63u) >> 6;
            for (size_t w = blk->free_word; w < words; w++) {
                uint64_t free_mask = ~blk->alloc_bits[w];
                if (free_mask != 0) {
                    int b = gc_ctz64(free_mask);
                    size_t idx = (w << 6) + (size_t)b;
                    if (idx < blk->capacity) {
                        uint64_t bit = 1ULL << b;
                        blk->alloc_bits[w] |= bit;
                        if (scan) {
                            blk->scan_bits[w] |= bit;
                        } else {
                            blk->scan_bits[w] &= ~bit;
                        }
                        blk->free_word = (uint16_t)w;
                        blk->live_count++;
                        __atomic_fetch_add(&g_gc.count, 1, __ATOMIC_RELAXED);
                        void *ptr = blk->data + idx * blk->slot_size;
                        if (scan) {
                            memset(ptr, 0, blk->slot_size);
                        }
                        gc_unlock();
                        return ptr;
                    }
                }
            }
        }
        g_gc.small_active[cls] = NULL;
    }
}

static inline void *gc_small_alloc(size_t size, bool scan) {
    int cls = gc_size_to_class(size);
    if (!__atomic_load_n(&g_multithreaded, __ATOMIC_ACQUIRE)) {
        GCSmallBlock *blk = g_gc.small_active[cls];
        if (blk != NULL && blk->bump_idx < blk->capacity) {
            uint16_t idx = blk->bump_idx++;
            size_t w = idx >> 6;
            uint64_t bit = 1ULL << (idx & 63);
            blk->alloc_bits[w] |= bit;
            if (scan) {
                blk->scan_bits[w] |= bit;
            } else {
                blk->scan_bits[w] &= ~bit;
            }
            blk->live_count++;
            __atomic_fetch_add(&g_gc.count, 1, __ATOMIC_RELAXED);
            void *ptr = blk->data + (size_t)idx * blk->slot_size;
            if (scan) {
                memset(ptr, 0, blk->slot_size);
            }
            return ptr;
        }
    }
    return gc_small_alloc_slow(cls, scan);
}

static void gc_mark_ptr(void *p);

static void gc_mark_object(GCObject *obj) {
    if (!obj || obj->marked) {
        return;
    }
    obj->marked = true;
    g_gc.marked_count++;
    if (obj->kind == GC_STRING) {
        return;
    }
    gc_mark_push((const uint8_t *)obj->ptr, obj->size);
}

static void gc_mark_ptr(void *p) {
    uintptr_t up = (uintptr_t)p;
    if (up < g_gc.min_ptr || up > g_gc.max_ptr || (up & (sizeof(void *) - 1)) != 0) {
        return;
    }
    GCSmallBlock *blk = gc_small_block_find(p);
    if (blk != NULL) {
        uintptr_t base = (uintptr_t)blk->data;
        if (up < base) {
            return;
        }
        uintptr_t off = up - base;
        uint16_t slot_size = blk->slot_size;
        if (off >= (uintptr_t)blk->capacity * slot_size || (off % slot_size) != 0) {
            return;
        }
        size_t idx = (size_t)(off / slot_size);
        size_t w = idx >> 6;
        uint64_t bit = 1ULL << (idx & 63);
        if (!(blk->alloc_bits[w] & bit) || (blk->mark_bits[w] & bit)) {
            return;
        }
        blk->mark_bits[w] |= bit;
        g_gc.marked_count++;
        if (blk->scan_bits[w] & bit) {
            gc_mark_push((const uint8_t *)p, slot_size);
        }
        return;
    }
    GCObject *obj = gc_table_find(p);
    if (obj != NULL) {
        gc_mark_object(obj);
    }
}

static void gc_drain_mark_stack(void) {
    while (g_gc.mark_stack_len > 0) {
        GCMarkItem item = g_gc.mark_stack[--g_gc.mark_stack_len];
        const uint8_t *cur = item.ptr;
        const uint8_t *end = cur + item.size;
        while (cur + sizeof(void *) <= end) {
            void *candidate = NULL;
            memcpy(&candidate, cur, sizeof(void *));
            gc_mark_ptr(candidate);
            cur += sizeof(void *);
        }
    }
}

#if defined(__clang__) || defined(__GNUC__)
__attribute__((no_sanitize("address"), noinline))
#endif
static void gc_scan_stack_range(uintptr_t lo, uintptr_t hi) {
    if (lo > hi) {
        uintptr_t tmp = lo;
        lo = hi;
        hi = tmp;
    }
    lo = (lo + sizeof(void *) - 1) & ~(sizeof(void *) - 1);
    for (uintptr_t addr = lo; addr + sizeof(void *) <= hi; addr += sizeof(void *)) {
        void *candidate = *(void *const *)addr;
        gc_mark_ptr(candidate);
    }
}

static void gc_free_object(GCObject *obj) {
    if (!obj) {
        return;
    }
    free(obj->ptr);
    obj->ptr = NULL;
    obj->next = g_gc.free_nodes;
    g_gc.free_nodes = obj;
}

static void *gc_register(void *ptr, size_t size, GCObjectKind kind) {
    gc_lock();
    GCObject *node = g_gc.free_nodes;
    if (node != NULL) {
        g_gc.free_nodes = node->next;
    } else {
        if (g_gc.slab_idx >= 4096 || g_gc.slabs == NULL) {
            GCSlab *slab = (GCSlab *)she_xmalloc(sizeof(GCSlab));
            slab->next = g_gc.slabs;
            g_gc.slabs = slab;
            g_gc.slab_idx = 0;
        }
        node = &g_gc.slabs->items[g_gc.slab_idx++];
    }
    node->ptr = ptr;
    node->size = size;
    node->kind = kind;
    node->marked = false;
    node->next = g_gc.head;
    g_gc.head = node;
    uintptr_t up = (uintptr_t)ptr;
    if (up < g_gc.min_ptr) g_gc.min_ptr = up;
    if (up > g_gc.max_ptr) g_gc.max_ptr = up;
    gc_table_insert(ptr, node);
    __atomic_fetch_add(&g_gc.count, 1, __ATOMIC_RELAXED);
    gc_unlock();
    return ptr;
}

typedef struct SheThreadArg {
#ifdef _WIN32
    HANDLE tid;
#else
    pthread_t tid;
#endif
    SheClosure *closure;
    bool joined;
    struct SheThreadArg *next;
} SheThreadArg;

static SheThreadArg *g_thread_args = NULL;

typedef struct SheThreadRecord {
    void *stack_bottom;
    volatile uintptr_t stack_top;
    jmp_buf regs;
    bool in_blocking;
    int blocking_depth;
    SheSchedState *sched;
    struct SheThreadRecord *next;
} SheThreadRecord;

static _Thread_local SheThreadRecord *t_thread_rec = NULL;
static SheThreadRecord *g_threads = NULL;

static void *she_current_stack_bottom(void) {
    if (t_thread_rec != NULL && t_thread_rec->stack_bottom != NULL) {
        return t_thread_rec->stack_bottom;
    }
    return g_gc.stack_bottom;
}

static void gc_mark_sched_fibers(SheSchedState *sched, uintptr_t current_sp) {
    if (!sched || !sched->initialized) {
        return;
    }
    SheFiber *f = sched->all_head;
    while (f != NULL) {
        if (f->state != FIBER_DONE) {
            if (f->closure != NULL) {
                gc_mark_ptr(f->closure);
            }
            if (f == sched->current) {
                if (f->stack_top != NULL && current_sp != 0) {
                    gc_scan_stack_range(current_sp, (uintptr_t)f->stack_top);
                }
            } else {
                if (f->stack_top != NULL && f->ctx.sp != 0) {
                    gc_scan_stack_range((uintptr_t)f->ctx.sp, (uintptr_t)f->stack_top);
                }
                gc_scan_stack_range((uintptr_t)(const void *)&f->ctx,
                                    (uintptr_t)(const void *)&f->ctx + sizeof(f->ctx));
            }
        }
        f = f->next_all;
    }
}

#if defined(__clang__) || defined(__GNUC__)
__attribute__((noinline))
#endif
static void gc_safepoint_locked(void) {
    if (!g_gc_requested || t_thread_rec == NULL) {
        return;
    }
    volatile uintptr_t sp_marker = 0;
    setjmp(t_thread_rec->regs);
    t_thread_rec->stack_top = (uintptr_t)(const void *)&sp_marker;
    uint64_t my_epoch = g_gc_epoch;
    g_safepoint_parked++;
    she_cond_signal(&g_gc_req_cv);
    while (g_gc_requested && g_gc_epoch == my_epoch) {
        she_cond_wait(&g_gc_done_cv, &g_gc_lock);
    }
    g_safepoint_parked--;
    if (g_safepoint_parked == 0) {
        she_cond_broadcast(&g_gc_done_cv);
    }
}

#if defined(__clang__) || defined(__GNUC__)
__attribute__((noinline))
#endif
static void she_gc_enter_blocking(void) {
    if (!__atomic_load_n(&g_multithreaded, __ATOMIC_ACQUIRE) || t_thread_rec == NULL) {
        return;
    }
    she_gc_sync_ensure();
    she_mutex_lock(&g_gc_lock);
    while (g_gc_requested) {
        gc_safepoint_locked();
    }
    if (t_thread_rec->blocking_depth == 0) {
        volatile uintptr_t sp_marker = 0;
        setjmp(t_thread_rec->regs);
        t_thread_rec->stack_top = (uintptr_t)(const void *)&sp_marker;
        t_thread_rec->in_blocking = true;
        g_blocking_threads++;
        she_cond_signal(&g_gc_req_cv);
    }
    t_thread_rec->blocking_depth++;
    she_mutex_unlock(&g_gc_lock);
}

static void she_gc_leave_blocking(void) {
    if (!__atomic_load_n(&g_multithreaded, __ATOMIC_ACQUIRE) || t_thread_rec == NULL) {
        return;
    }
    she_gc_sync_ensure();
    she_mutex_lock(&g_gc_lock);
    while (g_gc_requested) {
        she_cond_wait(&g_gc_done_cv, &g_gc_lock);
    }
    if (t_thread_rec->blocking_depth > 0) {
        t_thread_rec->blocking_depth--;
        if (t_thread_rec->blocking_depth == 0) {
            t_thread_rec->in_blocking = false;
            g_blocking_threads--;
        }
    }
    she_mutex_unlock(&g_gc_lock);
}

#if defined(__clang__) || defined(__GNUC__)
__attribute__((noinline))
#endif
void she_gc_safepoint(void) {
    if (!__atomic_load_n(&g_multithreaded, __ATOMIC_ACQUIRE) || t_thread_rec == NULL) {
        return;
    }
    if (!__atomic_load_n(&she_gc_requested_flag, __ATOMIC_RELAXED)) {
        return;
    }
    she_gc_sync_ensure();
    she_mutex_lock(&g_gc_lock);
    while (g_gc_requested) {
        gc_safepoint_locked();
    }
    she_mutex_unlock(&g_gc_lock);
}

#if defined(__clang__) || defined(__GNUC__)
__attribute__((noinline))
#endif
#if defined(__EMSCRIPTEN__)
static void gc_emscripten_scan_cb(void *begin, void *end) {
    gc_scan_stack_range((uintptr_t)begin, (uintptr_t)end);
}
#endif
static void she_gc_collect_locked(void) {
#if defined(__wasi__)
    /* WASI has no register/local-stack spill API (unlike Emscripten's
     * emscripten_scan_registers), so conservative stack scanning cannot
     * observe live pointers held in Wasm VM locals. Skip sweeping to avoid
     * freeing live objects. */
    g_gc.next_gc = g_gc.count * 2 + 65536;
    return;
#endif
    if (g_gc.collecting) {
        return;
    }
    g_gc.collecting = true;
    g_gc.marked_count = 0;

#if defined(__EMSCRIPTEN__)
    emscripten_scan_registers(gc_emscripten_scan_cb);
    emscripten_scan_stack(gc_emscripten_scan_cb);
#elif !defined(__wasm__) && !defined(__wasi__)
    jmp_buf regs;
    setjmp(regs);
    gc_scan_stack_range((uintptr_t)(const void *)&regs,
                        (uintptr_t)(const void *)&regs + sizeof(regs));
#endif

    volatile uintptr_t stack_top_marker = 0;
    uintptr_t self_sp = (uintptr_t)(const void *)&stack_top_marker;

    if (__atomic_load_n(&g_multithreaded, __ATOMIC_ACQUIRE) && g_threads != NULL) {
        SheThreadRecord *rec = g_threads;
        while (rec != NULL) {
            if (rec == t_thread_rec) {
                if (rec->sched && rec->sched->initialized) {
                    gc_mark_sched_fibers(rec->sched, self_sp);
                } else if (rec->stack_bottom != NULL) {
                    gc_scan_stack_range(self_sp, (uintptr_t)rec->stack_bottom);
                }
            } else {
                gc_scan_stack_range((uintptr_t)(const void *)&rec->regs,
                                    (uintptr_t)(const void *)&rec->regs + sizeof(rec->regs));
                if (rec->sched && rec->sched->initialized) {
                    gc_mark_sched_fibers(rec->sched, rec->stack_top);
                } else if (rec->stack_bottom != NULL && rec->stack_top != 0) {
                    gc_scan_stack_range(rec->stack_top, (uintptr_t)rec->stack_bottom);
                }
            }
            rec = rec->next;
        }
    } else if (g_sched.initialized) {
        gc_mark_sched_fibers(&g_sched, self_sp);
    } else if (g_gc.stack_bottom != NULL) {
        gc_scan_stack_range(self_sp, (uintptr_t)g_gc.stack_bottom);
    }

    for (size_t i = 0; i < g_gc.global_count; i++) {
        void *candidate = NULL;
        memcpy(&candidate, g_gc.global_roots[i], sizeof(void *));
        gc_mark_ptr(candidate);
    }

    for (SheThreadArg *ta = g_thread_args; ta != NULL; ta = ta->next) {
        if (ta->closure != NULL) {
            gc_mark_ptr(ta->closure);
        }
    }

    gc_drain_mark_stack();

    size_t large_count = 0;
    for (GCObject *o = g_gc.head; o != NULL; o = o->next) {
        if (!o->marked) {
            large_count++;
        }
    }
    bool rebuild_table = (large_count > g_gc.marked_count) && (g_gc.bucket_cap > 0);
    size_t total_live = 0;
    GCObject **prev = &g_gc.head;
    GCObject *cur = g_gc.head;
    while (cur != NULL) {
        if (cur->marked) {
            cur->marked = false;
            total_live++;
            prev = &cur->next;
            cur = cur->next;
        } else {
            GCObject *unreached = cur;
            cur = cur->next;
            *prev = cur;
            if (!rebuild_table) {
                gc_table_erase(unreached->ptr);
            }
            gc_free_object(unreached);
        }
    }
    if (rebuild_table) {
        memset(g_gc.buckets, 0, g_gc.bucket_cap * sizeof(GCTableEntry));
        g_gc.bucket_used = 0;
        size_t mask = g_gc.bucket_cap - 1;
        for (GCObject *o = g_gc.head; o != NULL; o = o->next) {
            size_t idx = gc_hash_ptr(o->ptr) & mask;
            while (g_gc.buckets[idx].key != NULL) {
                idx = (idx + 1) & mask;
            }
            g_gc.buckets[idx].key = o->ptr;
            g_gc.buckets[idx].val = o;
            g_gc.bucket_used++;
        }
    }

    for (int cls = 0; cls < GC_SMALL_CLASSES; cls++) {
        g_gc.small_active[cls] = NULL;
        g_gc.small_partial[cls] = NULL;
    }
    g_gc.small_empty = NULL;
    g_gc.small_empty_count = 0;

    GCSmallBlock **bprev = &g_gc.small_blocks;
    GCSmallBlock *bcur = g_gc.small_blocks;
    while (bcur != NULL) {
        GCSmallBlock *bnext = bcur->next;
        size_t words = ((size_t)bcur->capacity + 63u) >> 6;
        uint16_t live = 0;
        for (size_t w = 0; w < words; w++) {
            uint64_t m = bcur->mark_bits[w];
            bcur->alloc_bits[w] = m;
            bcur->mark_bits[w] = 0;
            bcur->scan_bits[w] &= m;
            if (m != 0) {
                live += (uint16_t)gc_popcount64(m);
            }
        }
        bcur->live_count = live;
        total_live += live;
        if (live == 0) {
            if (g_gc.small_empty_count < GC_SMALL_EMPTY_CACHE_MAX) {
                bcur->bump_idx = 0;
                bcur->free_word = 0;
                bcur->next_avail = g_gc.small_empty;
                g_gc.small_empty = bcur;
                g_gc.small_empty_count++;
                bprev = &bcur->next;
            } else {
                *bprev = bnext;
                gc_small_map_erase(bcur);
                gc_free_block_64k(bcur);
            }
        } else {
            if (live < bcur->capacity) {
                bcur->free_word = 0;
                bcur->next_avail = g_gc.small_partial[bcur->size_class];
                g_gc.small_partial[bcur->size_class] = bcur;
            } else {
                bcur->next_avail = NULL;
            }
            bprev = &bcur->next;
        }
        bcur = bnext;
    }

    __atomic_store_n(&g_gc.count, total_live, __ATOMIC_RELAXED);
    size_t next_thresh = total_live * 2 + total_live / 2;
    __atomic_store_n(&g_gc.next_gc, next_thresh > GC_MIN_THRESHOLD ? next_thresh : GC_MIN_THRESHOLD, __ATOMIC_RELAXED);
    g_gc.collecting = false;
}

static void gc_maybe_collect(void) {
    if (!__atomic_load_n(&g_multithreaded, __ATOMIC_ACQUIRE)) {
        if (!g_gc.collecting && g_gc.stack_bottom != NULL && g_gc.count >= g_gc.next_gc) {
            she_gc_collect_locked();
        }
        return;
    }
    if (!__atomic_load_n(&she_gc_requested_flag, __ATOMIC_RELAXED) &&
        __atomic_load_n(&g_gc.count, __ATOMIC_RELAXED) < __atomic_load_n(&g_gc.next_gc, __ATOMIC_RELAXED)) {
        return;
    }
    she_gc_sync_ensure();
    she_mutex_lock(&g_gc_lock);
    if (g_gc_requested) {
        gc_safepoint_locked();
        she_mutex_unlock(&g_gc_lock);
        return;
    }
    if (!g_gc.collecting && g_gc.stack_bottom != NULL && g_gc.count >= g_gc.next_gc) {
        while (g_gc_requested || g_safepoint_parked > 0) {
            if (g_gc_requested) {
                gc_safepoint_locked();
            } else {
                she_cond_wait(&g_gc_done_cv, &g_gc_lock);
            }
        }
        if (!g_gc.collecting && g_gc.count >= g_gc.next_gc) {
            g_gc_requested = true;
            __atomic_store_n(&she_gc_requested_flag, 1, __ATOMIC_RELEASE);
            while ((g_safepoint_parked + g_blocking_threads) < g_active_threads - 1) {
                she_cond_wait(&g_gc_req_cv, &g_gc_lock);
            }
            she_gc_collect_locked();
            g_gc_epoch++;
            g_gc_requested = false;
            __atomic_store_n(&she_gc_requested_flag, 0, __ATOMIC_RELEASE);
            she_cond_broadcast(&g_gc_done_cv);
        }
    }
    she_mutex_unlock(&g_gc_lock);
}

static char g_empty_buf[1] = { '\0' };
static SheString g_empty_str = { 0, g_empty_buf };
static char g_ascii_buf[256][2];
static SheString g_ascii_chars[256];
static SheString g_small_int_strs[1024];
static char g_small_int_bufs[1024][8];
static uint64_t g_hash_seed = 0;
static int g_ascii_inited = 0;

static void she_init_static_strings(void) {
    if (__atomic_load_n(&g_ascii_inited, __ATOMIC_ACQUIRE)) {
        return;
    }
    gc_lock();
    if (!__atomic_load_n(&g_ascii_inited, __ATOMIC_RELAXED)) {
        for (int i = 0; i < 256; i++) {
            g_ascii_buf[i][0] = (char)i;
            g_ascii_buf[i][1] = '\0';
            g_ascii_chars[i].data = g_ascii_buf[i];
            g_ascii_chars[i].length = 1;
        }
        for (int i = 0; i < 1024; i++) {
            int len = snprintf(g_small_int_bufs[i], sizeof(g_small_int_bufs[i]), "%d", i);
            g_small_int_strs[i].length = len;
            g_small_int_strs[i].data = g_small_int_bufs[i];
        }
        uint64_t seed = 0;
#ifdef _WIN32
        seed = (uint64_t)GetTickCount64() ^ ((uint64_t)GetCurrentProcessId() << 32) ^ (uintptr_t)&g_hash_seed;
#else
        FILE *uf = fopen("/dev/urandom", "rb");
        if (uf) {
            if (fread(&seed, 1, sizeof(seed), uf) != sizeof(seed)) {
                seed = (uint64_t)time(NULL) ^ ((uint64_t)getpid() << 32) ^ (uintptr_t)&g_hash_seed;
            }
            fclose(uf);
        } else {
            seed = (uint64_t)time(NULL) ^ ((uint64_t)getpid() << 32) ^ (uintptr_t)&g_hash_seed;
        }
#endif
        g_hash_seed = seed;
        __atomic_store_n(&g_ascii_inited, 1, __ATOMIC_RELEASE);
    }
    gc_unlock();
}

void *she_raw_malloc(int64_t size) {
    if (size <= 0) return malloc(1);
    return malloc((size_t)size);
}

int64_t she_raw_strlen(const char *s) {
    if (!s) return 0;
    return (int64_t)strlen(s);
}

void she_gc_init(void *stack_bottom) {
    she_init_static_strings();
    g_gc.stack_bottom = stack_bottom;
    if (t_thread_rec == NULL) {
        SheThreadRecord *rec = (SheThreadRecord *)she_xcalloc(1, sizeof(SheThreadRecord));
        rec->stack_bottom = stack_bottom;
        rec->sched = &g_sched;
        t_thread_rec = rec;
        she_gc_sync_ensure();
        she_mutex_lock(&g_gc_lock);
        rec->next = g_threads;
        g_threads = rec;
        she_mutex_unlock(&g_gc_lock);
    }
}

void she_gc_register_global(void *global_slot_addr) {
    if (global_slot_addr == NULL) {
        return;
    }
    gc_lock();
    if (g_gc.global_count >= g_gc.global_cap) {
        size_t new_cap = g_gc.global_cap == 0 ? 64 : g_gc.global_cap * 2;
        g_gc.global_roots = (void **)she_xrealloc(g_gc.global_roots, new_cap * sizeof(void *));
        g_gc.global_cap = new_cap;
    }
    g_gc.global_roots[g_gc.global_count++] = global_slot_addr;
    gc_unlock();
}

#if defined(__clang__) || defined(__GNUC__)
__attribute__((noinline))
#endif
void she_gc_collect(void) {
    if (!__atomic_load_n(&g_multithreaded, __ATOMIC_ACQUIRE)) {
        she_gc_collect_locked();
        return;
    }
    she_gc_sync_ensure();
    she_mutex_lock(&g_gc_lock);
    while (g_gc_requested || g_safepoint_parked > 0) {
        if (g_gc_requested) {
            gc_safepoint_locked();
            she_mutex_unlock(&g_gc_lock);
            return;
        }
        she_cond_wait(&g_gc_done_cv, &g_gc_lock);
    }
    g_gc_requested = true;
    __atomic_store_n(&she_gc_requested_flag, 1, __ATOMIC_RELEASE);
    while ((g_safepoint_parked + g_blocking_threads) < g_active_threads - 1) {
        she_cond_wait(&g_gc_req_cv, &g_gc_lock);
    }
    she_gc_collect_locked();
    g_gc_epoch++;
    g_gc_requested = false;
    __atomic_store_n(&she_gc_requested_flag, 0, __ATOMIC_RELEASE);
    she_cond_broadcast(&g_gc_done_cv);
    she_mutex_unlock(&g_gc_lock);
}

int64_t she_gc_count(void) {
    gc_lock();
    int64_t c = (int64_t)g_gc.count;
    gc_unlock();
    return c;
}

typedef struct SheSyncMutexNode {
#ifdef _WIN32
    CRITICAL_SECTION mutex;
#else
    pthread_mutex_t mutex;
#endif
    struct SheSyncMutexNode *next;
} SheSyncMutexNode;

static SheSyncMutexNode *g_sync_mutexes = NULL;

void she_gc_shutdown(void) {
    GCObject *cur = g_gc.head;
    while (cur != NULL) {
        GCObject *next = cur->next;
        free(cur->ptr);
        cur = next;
    }
    g_gc.head = NULL;
    g_gc.free_nodes = NULL;
    GCSlab *slab = g_gc.slabs;
    while (slab != NULL) {
        GCSlab *next = slab->next;
        free(slab);
        slab = next;
    }
    g_gc.slabs = NULL;
    g_gc.slab_idx = 4096;
    g_gc.min_ptr = UINTPTR_MAX;
    g_gc.max_ptr = 0;
    free(g_gc.buckets);
    g_gc.buckets = NULL;
    g_gc.bucket_cap = 0;
    g_gc.bucket_used = 0;
    GCSmallBlock *sb = g_gc.small_blocks;
    while (sb != NULL) {
        GCSmallBlock *next = sb->next;
        gc_free_block_64k(sb);
        sb = next;
    }
    g_gc.small_blocks = NULL;
    for (int cls = 0; cls < GC_SMALL_CLASSES; cls++) {
        g_gc.small_active[cls] = NULL;
        g_gc.small_partial[cls] = NULL;
    }
    g_gc.small_empty = NULL;
    g_gc.small_empty_count = 0;
    free(g_gc.small_map);
    g_gc.small_map = NULL;
    g_gc.small_map_cap = 0;
    g_gc.small_map_used = 0;
    free(g_gc.mark_stack);
    g_gc.mark_stack = NULL;
    g_gc.mark_stack_len = 0;
    g_gc.mark_stack_cap = 0;
    free(g_gc.global_roots);
    g_gc.global_roots = NULL;
    g_gc.global_count = 0;
    g_gc.global_cap = 0;
    g_gc.stack_bottom = NULL;
    g_gc.count = 0;
    g_gc.next_gc = GC_MIN_THRESHOLD;

    if (g_sched.initialized) {
        she_mutex_lock(&g_gc_lock);
        for (SheWaitQ *wq = g_waitqs; wq != NULL; wq = wq->next) {
            she_mutex_lock(&wq->mu);
            SheFiber **prev = &wq->head;
            SheFiber *cur = wq->head;
            SheFiber *last_kept = NULL;
            while (cur != NULL) {
                SheFiber *nxt = cur->next_sched;
                if (cur->owner_sched == &g_sched) {
                    *prev = nxt;
                    cur->next_sched = NULL;
                } else {
                    last_kept = cur;
                    prev = &cur->next_sched;
                }
                cur = nxt;
            }
            wq->tail = last_kept;
            she_mutex_unlock(&wq->mu);
        }
        she_mutex_unlock(&g_gc_lock);

        SheFiber *f = g_sched.all_head;
        while (f != NULL) {
            SheFiber *nxt = f->next_all;
            if (f != &g_sched.main_fiber) {
                she_fiber_free_stack(f->stack_base);
                free(f);
            }
            f = nxt;
        }
        for (int i = 0; i < g_sched.free_stack_count; i++) {
            she_fiber_free_stack(g_sched.free_stacks[i]);
        }
        free(g_sched.by_id);
        memset(&g_sched, 0, sizeof(g_sched));
    }

    SheWaitQ *wq = g_waitqs;
    while (wq != NULL) {
        SheWaitQ *nxt = wq->next;
        she_mutex_destroy(&wq->mu);
        free(wq);
        wq = nxt;
    }
    g_waitqs = NULL;

    SheThreadRecord *tr = g_threads;
    while (tr != NULL) {
        SheThreadRecord *nxt = tr->next;
        if (tr == t_thread_rec) {
            t_thread_rec = NULL;
        }
        free(tr);
        tr = nxt;
    }
    g_threads = NULL;

    SheThreadArg *ta = g_thread_args;
    while (ta != NULL) {
        SheThreadArg *nxt = ta->next;
        free(ta);
        ta = nxt;
    }
    g_thread_args = NULL;

    SheSyncMutexNode *sm = g_sync_mutexes;
    while (sm != NULL) {
        SheSyncMutexNode *nxt = sm->next;
#ifdef _WIN32
        DeleteCriticalSection(&sm->mutex);
#else
        pthread_mutex_destroy(&sm->mutex);
#endif
        free(sm);
        sm = nxt;
    }
    g_sync_mutexes = NULL;
}

void *she_alloc(int64_t size) {
    if (size <= 0) {
        size = 1;
    }
    if (size <= GC_SMALL_MAX_SIZE) {
        gc_maybe_collect();
        return gc_small_alloc((size_t)size, true);
    }
    void *mem = calloc(1, (size_t)size);
    if (!mem) {
        fprintf(stderr, "Runtime error: out of memory in she_alloc\n");
        exit(1);
    }
    gc_maybe_collect();
    return gc_register(mem, (size_t)size, GC_RAW);
}

static void *she_alloc_atomic(int64_t size) {
    if (size <= 0) {
        size = 1;
    }
    if (size <= GC_SMALL_MAX_SIZE) {
        gc_maybe_collect();
        void *mem = gc_small_alloc((size_t)size, false);
        memset(mem, 0, (size_t)size);
        return mem;
    }
    void *mem = calloc(1, (size_t)size);
    if (!mem) {
        fprintf(stderr, "Runtime error: out of memory in she_alloc_atomic\n");
        exit(1);
    }
    gc_maybe_collect();
    return gc_register(mem, (size_t)size, GC_STRING);
}

SheString *she_str_from_cstr(const char *s, int64_t len) {
    if (len <= 0) {
        return &g_empty_str;
    }
    if (len == 1 && s != NULL) {
        if (!__atomic_load_n(&g_ascii_inited, __ATOMIC_ACQUIRE)) {
            she_init_static_strings();
        }
        return &g_ascii_chars[(uint8_t)s[0]];
    }
    if ((uint64_t)len > SIZE_MAX - sizeof(SheString) - 1) {
        fprintf(stderr, "Runtime error: string length overflow\n");
        exit(1);
    }
    size_t total_sz = sizeof(SheString) + (size_t)len + 1;
    SheString *str;
    bool is_small = total_sz <= GC_SMALL_MAX_SIZE;
    if (is_small) {
        gc_maybe_collect();
        str = (SheString *)gc_small_alloc(total_sz, false);
    } else {
        str = (SheString *)malloc(total_sz);
        if (!str) {
            fprintf(stderr, "Runtime error: out of memory in she_str_from_cstr\n");
            exit(1);
        }
    }
    str->length = len;
    str->data = (char *)(str + 1);
    if (s != NULL) {
        memcpy(str->data, s, (size_t)len);
    } else {
        memset(str->data, 0, (size_t)len);
    }
    str->data[len] = '\0';
    if (is_small) {
        return str;
    }
    gc_maybe_collect();
    return (SheString *)gc_register(str, (int64_t)total_sz, GC_STRING);
}

SheString *she_str_concat(const SheString *a, const SheString *b) {
    int64_t la = a ? a->length : 0;
    int64_t lb = b ? b->length : 0;
    if (la == 0 && b != NULL) {
        return (SheString *)b;
    }
    if (lb == 0 && a != NULL) {
        return (SheString *)a;
    }
    if (la < 0 || lb < 0 || la > INT64_MAX - lb ||
        (uint64_t)(la + lb) > SIZE_MAX - sizeof(SheString) - 1) {
        fprintf(stderr, "Runtime error: string concat length overflow\n");
        exit(1);
    }
    int64_t total = la + lb;
    size_t total_sz = sizeof(SheString) + (size_t)total + 1;
    SheString *str;
    bool is_small = total_sz <= GC_SMALL_MAX_SIZE;
    if (is_small) {
        gc_maybe_collect();
        str = (SheString *)gc_small_alloc(total_sz, false);
    } else {
        str = (SheString *)malloc(total_sz);
        if (!str) {
            fprintf(stderr, "Runtime error: out of memory in she_str_concat\n");
            exit(1);
        }
    }
    str->length = total;
    str->data = (char *)(str + 1);
    if (la > 0) {
        memcpy(str->data, a->data, (size_t)la);
    }
    if (lb > 0) {
        memcpy(str->data + la, b->data, (size_t)lb);
    }
    str->data[total] = '\0';
    if (is_small) {
        return str;
    }
    gc_maybe_collect();
    return (SheString *)gc_register(str, (int64_t)total_sz, GC_STRING);
}

int8_t she_str_eq(const SheString *a, const SheString *b) {
    if (a == b) {
        return 1;
    }
    if (!a || !b) {
        return 0;
    }
    if (a->length != b->length) {
        return 0;
    }
    return memcmp(a->data, b->data, (size_t)a->length) == 0 ? 1 : 0;
}

SheString *she_str_at(const SheString *s, int64_t idx) {
    if (!s || idx < 0 || idx >= s->length) {
        return &g_empty_str;
    }
    if (!__atomic_load_n(&g_ascii_inited, __ATOMIC_ACQUIRE)) {
        she_init_static_strings();
    }
    return &g_ascii_chars[(uint8_t)s->data[idx]];
}

SheString *she_str_slice(const SheString *s, int64_t start, int64_t end) {
    if (!s || s->length <= 0) {
        return &g_empty_str;
    }
    int64_t lo = start < 0 ? 0 : start;
    int64_t hi = end > s->length ? s->length : end;
    if (lo >= hi) {
        return &g_empty_str;
    }
    if (lo == 0 && hi == s->length) {
        return (SheString *)s;
    }
    const volatile SheString *keep_s = s;
    SheString *res = she_str_from_cstr(s->data + lo, hi - lo);
    (void)keep_s;
    return res;
}

int64_t she_str_index_of_from(const SheString *s, const SheString *sub, int64_t start) {
    if (!s || !sub) {
        return -1;
    }
    int64_t n = s->length;
    int64_t m = sub->length;
    if (start < 0) {
        start = 0;
    }
    if (m == 0) {
        return start <= n ? start : -1;
    }
    if (m > n || start > n - m) {
        return -1;
    }
    const char *hay = s->data;
    const char *needle = sub->data;
    char first = needle[0];
    int64_t limit = n - m;
    for (int64_t i = start; i <= limit; ) {
        const char *hit = (const char *)memchr(hay + i, (unsigned char)first, (size_t)(limit - i + 1));
        if (!hit) {
            return -1;
        }
        int64_t pos = hit - hay;
        if (m == 1 || memcmp(hit + 1, needle + 1, (size_t)(m - 1)) == 0) {
            return pos;
        }
        i = pos + 1;
    }
    return -1;
}

int64_t she_str_index_of(const SheString *s, const SheString *sub) {
    return she_str_index_of_from(s, sub, 0);
}

int64_t she_str_charcode(const SheString *s) {
    if (!s || s->length <= 0) {
        return -1;
    }
    return (unsigned char)s->data[0];
}

int64_t she_str_byte_at(const SheString *s, int64_t idx) {
    if (!s || idx < 0 || idx >= s->length) {
        return -1;
    }
    return (unsigned char)s->data[idx];
}

SheString *she_str_join(const SheList *parts, const SheString *sep) {
    if (!parts || parts->count <= 0) {
        return she_str_from_cstr("", 0);
    }
    const SheList * volatile keep_parts = parts;
    const SheString * volatile keep_sep = sep;
    int64_t n = parts->count;
    SheString **items = (SheString **)parts->data;
    int64_t sep_len = sep ? sep->length : 0;
    const char *sep_data = (sep && sep->data) ? sep->data : "";

    if (sep_len < 0) {
        sep_len = 0;
    }
    if (sep_len > 0 && (uint64_t)(n - 1) > (uint64_t)INT64_MAX / (uint64_t)sep_len) {
        fprintf(stderr, "Runtime error: string join length overflow\n");
        exit(1);
    }
    int64_t total = (n - 1) * sep_len;
    for (int64_t i = 0; i < n; ++i) {
        if (items[i] && items[i]->length > 0) {
            if (items[i]->length > INT64_MAX - total) {
                fprintf(stderr, "Runtime error: string join length overflow\n");
                exit(1);
            }
            total += items[i]->length;
        }
    }
    if ((uint64_t)total > SIZE_MAX - sizeof(SheString) - 1) {
        fprintf(stderr, "Runtime error: string join length overflow\n");
        exit(1);
    }
    size_t total_sz = sizeof(SheString) + (size_t)total + 1;
    bool is_small = total_sz <= GC_SMALL_MAX_SIZE;
    SheString *res;
    if (is_small) {
        gc_maybe_collect();
        res = (SheString *)gc_small_alloc(total_sz, false);
    } else {
        res = (SheString *)malloc(total_sz);
        if (!res) {
            fprintf(stderr, "Runtime error: out of memory in she_str_join\n");
            exit(1);
        }
    }
    res->length = total;
    res->data = (char *)(res + 1);
    char *dst = res->data;
    for (int64_t i = 0; i < n; ++i) {
        if (i > 0 && sep_len > 0) {
            memcpy(dst, sep_data, (size_t)sep_len);
            dst += sep_len;
        }
        if (items[i] && items[i]->length > 0 && items[i]->data) {
            memcpy(dst, items[i]->data, (size_t)items[i]->length);
            dst += items[i]->length;
        }
    }
    res->data[total] = '\0';
    if (!is_small) {
        gc_maybe_collect();
        gc_register(res, (int64_t)total_sz, GC_STRING);
    }
    (void)keep_parts;
    (void)keep_sep;
    return res;
}

SheString *she_str_from_charcode(int64_t code) {
    char c = (char)(code & 0xFF);
    return she_str_from_cstr(&c, 1);
}

static size_t she_utf8_encode(int32_t cp, char out[4]) {
    uint32_t u = (uint32_t)cp;
    if (u < 0x80) {
        out[0] = (char)u;
        return 1;
    } else if (u < 0x800) {
        out[0] = (char)(0xC0 | (u >> 6));
        out[1] = (char)(0x80 | (u & 0x3F));
        return 2;
    } else if (u < 0x10000) {
        out[0] = (char)(0xE0 | (u >> 12));
        out[1] = (char)(0x80 | ((u >> 6) & 0x3F));
        out[2] = (char)(0x80 | (u & 0x3F));
        return 3;
    } else if (u <= 0x10FFFF) {
        out[0] = (char)(0xF0 | (u >> 18));
        out[1] = (char)(0x80 | ((u >> 12) & 0x3F));
        out[2] = (char)(0x80 | ((u >> 6) & 0x3F));
        out[3] = (char)(0x80 | (u & 0x3F));
        return 4;
    }
    out[0] = '?';
    return 1;
}

SheString *she_char_to_str(int32_t cp) {
    char buf[4];
    size_t n = she_utf8_encode(cp, buf);
    return she_str_from_cstr(buf, (int64_t)n);
}

void she_print_char(int32_t cp) {
    char buf[4];
    size_t n = she_utf8_encode(cp, buf);
    fwrite(buf, 1, n, stdout);
}

int32_t she_str_char_at(const SheString *s, int64_t idx) {
    if (!s || !s->data || idx < 0 || idx >= s->length) return 0;
    const uint8_t *p = (const uint8_t *)s->data + idx;
    uint8_t b0 = p[0];
    if (b0 < 0x80) return (int32_t)b0;
    if ((b0 & 0xE0) == 0xC0 && idx + 1 < s->length) {
        return (int32_t)(((b0 & 0x1F) << 6) | (p[1] & 0x3F));
    }
    if ((b0 & 0xF0) == 0xE0 && idx + 2 < s->length) {
        return (int32_t)(((b0 & 0x0F) << 12) | ((p[1] & 0x3F) << 6) | (p[2] & 0x3F));
    }
    if ((b0 & 0xF8) == 0xF0 && idx + 3 < s->length) {
        return (int32_t)(((b0 & 0x07) << 18) | ((p[1] & 0x3F) << 12) | ((p[2] & 0x3F) << 6) | (p[3] & 0x3F));
    }
    return (int32_t)b0;
}

SheString *she_int_to_str(int64_t n) {
    if (!__atomic_load_n(&g_ascii_inited, __ATOMIC_ACQUIRE)) {
        she_init_static_strings();
    }
    if ((uint64_t)n < 1024ULL) {
        return &g_small_int_strs[n];
    }
    char buf[32];
    int pos = 31;
    buf[pos] = '\0';
    uint64_t u = (n < 0) ? (uint64_t)(-(n + 1)) + 1ULL : (uint64_t)n;
    do {
        buf[--pos] = (char)('0' + (u % 10ULL));
        u /= 10ULL;
    } while (u > 0ULL);
    if (n < 0) {
        buf[--pos] = '-';
    }
    return she_str_from_cstr(buf + pos, (int64_t)(31 - pos));
}

SheString *she_uint_to_str(uint64_t n) {
    if (!__atomic_load_n(&g_ascii_inited, __ATOMIC_ACQUIRE)) {
        she_init_static_strings();
    }
    if (n < 1024ULL) {
        return &g_small_int_strs[n];
    }
    char buf[32];
    int pos = 31;
    buf[pos] = '\0';
    do {
        buf[--pos] = (char)('0' + (n % 10ULL));
        n /= 10ULL;
    } while (n > 0ULL);
    return she_str_from_cstr(buf + pos, (int64_t)(31 - pos));
}

SheString *she_double_to_str(double v) {
    char buf[64];
    int n = snprintf(buf, sizeof(buf), "%g", v);
    return she_str_from_cstr(buf, n);
}

static int she_is_valid_double_fmt(const char *fmt) {
    if (!fmt || fmt[0] != '%') return 0;
    const char *p = fmt + 1;
    while (*p == '-' || *p == '+' || *p == ' ' || *p == '#' || *p == '0') p++;
    int width = 0;
    while (*p >= '0' && *p <= '9') {
        width = width * 10 + (*p - '0');
        if (width > 1024) return 0;
        p++;
    }
    if (*p == '.') {
        p++;
        int prec = 0;
        while (*p >= '0' && *p <= '9') {
            prec = prec * 10 + (*p - '0');
            if (prec > 1024) return 0;
            p++;
        }
    }
    switch (*p) {
        case 'f': case 'F': case 'e': case 'E':
        case 'g': case 'G': case 'a': case 'A':
            return p[1] == '\0';
        default:
            return 0;
    }
}

int64_t she_fmt_double(char *buf, int64_t sz, const char *fmt, double val) {
    if (!buf || sz <= 0 || !she_is_valid_double_fmt(fmt)) {
        if (buf && sz > 0) buf[0] = '\0';
        return 0;
    }
    return (int64_t)snprintf(buf, (size_t)sz, fmt, val);
}

SheString *she_bool_to_str(int8_t v) {
    return v ? she_str_from_cstr("true", 4) : she_str_from_cstr("false", 5);
}

SheList *she_list_new(int64_t elem_size, int64_t initial_count) {
    if (elem_size <= 0) {
        elem_size = 8;
    }
    if (initial_count < 0) {
        initial_count = 0;
    }
    gc_maybe_collect();
    SheList *list = (SheList *)gc_small_alloc(sizeof(SheList), true);
    list->count = initial_count;
    list->elem_size = elem_size;
    if (initial_count == 0) {
        if (elem_size <= (int64_t)sizeof(list->inline_buf)) {
            list->data = list->inline_buf;
            list->capacity = (int64_t)sizeof(list->inline_buf) / elem_size;
        } else {
            list->data = NULL;
            list->capacity = 0;
        }
        return list;
    }
    if ((uint64_t)initial_count > (uint64_t)INT64_MAX / (uint64_t)elem_size) {
        fprintf(stderr, "Runtime error: list size overflow in she_list_new\n");
        exit(1);
    }
    size_t bytes = (size_t)initial_count * (size_t)elem_size;
    if (bytes <= sizeof(list->inline_buf)) {
        list->data = list->inline_buf;
        list->capacity = (int64_t)sizeof(list->inline_buf) / elem_size;
        return list;
    }
    list->capacity = 0;
    list->data = NULL;
    uint8_t *buf = (elem_size >= (int64_t)sizeof(void *))
        ? (uint8_t *)she_alloc((int64_t)bytes)
        : (uint8_t *)she_alloc_atomic((int64_t)bytes);
    list->data = buf;
    list->capacity = initial_count;
    return list;
}

#if defined(__GNUC__) || defined(__clang__)
__attribute__((noinline))
#endif
static void she_list_append_grow(SheList *list) {
    if (list->capacity > INT64_MAX / 2) {
        fprintf(stderr, "Runtime error: list capacity overflow\n");
        exit(1);
    }
    int64_t new_cap = list->capacity == 0 ? 8 : list->capacity * 2;
    if (list->elem_size > 0 && (uint64_t)new_cap > (uint64_t)INT64_MAX / (uint64_t)list->elem_size) {
        fprintf(stderr, "Runtime error: list capacity overflow\n");
        exit(1);
    }
    size_t new_bytes = (size_t)new_cap * (size_t)list->elem_size;
    uint8_t *new_data = (list->elem_size >= (int64_t)sizeof(void *))
        ? (uint8_t *)she_alloc((int64_t)new_bytes)
        : (uint8_t *)she_alloc_atomic((int64_t)new_bytes);
    if (list->count > 0 && list->data != NULL) {
        memcpy(new_data, list->data, (size_t)list->count * (size_t)list->elem_size);
    }
    list->capacity = new_cap;
    list->data = new_data;
}

void she_list_append(SheList * restrict list, const void * restrict elem_ptr) {
    if (__builtin_expect(!list, 0)) {
        return;
    }
    if (__builtin_expect(list->count >= list->capacity, 0)) {
        she_list_append_grow(list);
    }
    int64_t esz = list->elem_size;
    if (esz == 8) {
        uint64_t v;
        memcpy(&v, elem_ptr, 8);
        ((uint64_t *)list->data)[list->count] = v;
    } else if (esz == 1) {
        list->data[list->count] = *(const uint8_t *)elem_ptr;
    } else if (esz == 4) {
        uint32_t v;
        memcpy(&v, elem_ptr, 4);
        ((uint32_t *)list->data)[list->count] = v;
    } else {
        memcpy(list->data + list->count * esz, elem_ptr, (size_t)esz);
    }
    list->count++;
}

static void runtime_abort(int64_t line, const char *msg) {
    fprintf(stderr, "Runtime error (line %lld): %s\n", (long long)line, msg);
    exit(1);
}

#if defined(__GNUC__) || defined(__clang__)
__attribute__((noinline, noreturn))
#endif
static void she_list_oob_abort(const SheList *list, int64_t idx, int64_t line) {
    char buf[128];
    snprintf(buf, sizeof(buf), "List index %lld out of bounds (length %lld)",
             (long long)idx, (long long)(list ? list->count : 0));
    runtime_abort(line, buf);
    exit(1);
}

void she_list_get(const SheList * restrict list, int64_t idx, void * restrict out_ptr, int64_t line) {
    if (__builtin_expect(!list || (uint64_t)idx >= (uint64_t)list->count, 0)) {
        she_list_oob_abort(list, idx, line);
    }
    int64_t esz = list->elem_size;
    if (esz == 8) {
        uint64_t v = ((const uint64_t *)list->data)[idx];
        memcpy(out_ptr, &v, 8);
    } else if (esz == 1) {
        *(uint8_t *)out_ptr = list->data[idx];
    } else if (esz == 4) {
        uint32_t v = ((const uint32_t *)list->data)[idx];
        memcpy(out_ptr, &v, 4);
    } else if (esz == 2) {
        uint16_t v = ((const uint16_t *)list->data)[idx];
        memcpy(out_ptr, &v, 2);
    } else {
        memcpy(out_ptr, list->data + idx * esz, (size_t)esz);
    }
}

void she_list_set(SheList * restrict list, int64_t idx, const void * restrict in_ptr, int64_t line) {
    if (__builtin_expect(!list || (uint64_t)idx >= (uint64_t)list->count, 0)) {
        she_list_oob_abort(list, idx, line);
    }
    int64_t esz = list->elem_size;
    if (esz == 8) {
        uint64_t v;
        memcpy(&v, in_ptr, 8);
        ((uint64_t *)list->data)[idx] = v;
    } else if (esz == 1) {
        list->data[idx] = *(const uint8_t *)in_ptr;
    } else if (esz == 4) {
        uint32_t v;
        memcpy(&v, in_ptr, 4);
        ((uint32_t *)list->data)[idx] = v;
    } else if (esz == 2) {
        uint16_t v;
        memcpy(&v, in_ptr, 2);
        ((uint16_t *)list->data)[idx] = v;
    } else {
        memcpy(list->data + idx * esz, in_ptr, (size_t)esz);
    }
}

void she_array_oob(int64_t idx, int64_t len, int64_t line) {
    char buf[128];
    snprintf(buf, sizeof(buf), "Array index %lld out of bounds (length %lld)",
             (long long)idx, (long long)len);
    runtime_abort(line, buf);
}

void she_list_delete(SheList *list, int64_t idx) {
    if (!list || idx < 0 || idx >= list->count) {
        return;
    }
    int64_t tail = list->count - idx - 1;
    if (tail > 0) {
        memmove(list->data + idx * list->elem_size,
                list->data + (idx + 1) * list->elem_size,
                (size_t)tail * (size_t)list->elem_size);
    }
    list->count--;
    memset(list->data + list->count * list->elem_size, 0, (size_t)list->elem_size);
}

SheList *she_list_slice(const SheList *list, int64_t start, int64_t end) {
    if (!list || list->count <= 0) {
        return she_list_new(list ? list->elem_size : 8, 0);
    }
    int64_t lo = start < 0 ? 0 : start;
    int64_t hi = end > list->count ? list->count : end;
    if (lo >= hi) {
        return she_list_new(list->elem_size, 0);
    }
    int64_t n = hi - lo;
    SheList *out = she_list_new(list->elem_size, n);
    memcpy(out->data, list->data + lo * list->elem_size, (size_t)n * (size_t)list->elem_size);
    return out;
}

SheSlice *she_slice_from_list(SheList *list, int64_t start, int64_t end) {
    int64_t total = list ? list->count : 0;
    int64_t lo = start < 0 ? 0 : start;
    int64_t hi = end > total ? total : end;
    if (lo > hi) {
        hi = lo;
    }
    SheSlice *s = (SheSlice *)she_alloc((int64_t)sizeof(SheSlice));
    s->owner = (void *)list;
    s->offset = lo;
    s->len = hi - lo;
    s->elem_size = list ? list->elem_size : 8;
    s->owner_is_list = 1;
    return s;
}

SheSlice *she_slice_from_buf(void *owner, int64_t total_len, int64_t elem_size, int64_t start, int64_t end) {
    int64_t lo = start < 0 ? 0 : start;
    int64_t hi = end > total_len ? total_len : end;
    if (lo > hi) {
        hi = lo;
    }
    SheSlice *s = (SheSlice *)she_alloc((int64_t)sizeof(SheSlice));
    s->owner = owner;
    s->offset = lo;
    s->len = hi - lo;
    s->elem_size = elem_size > 0 ? elem_size : 8;
    s->owner_is_list = 0;
    return s;
}

SheSlice *she_slice_sub(const SheSlice *src, int64_t start, int64_t end) {
    int64_t total = src ? src->len : 0;
    int64_t lo = start < 0 ? 0 : start;
    if (lo > total) {
        lo = total;
    }
    int64_t hi = end > total ? total : end;
    if (lo > hi) {
        hi = lo;
    }
    SheSlice *s = (SheSlice *)she_alloc((int64_t)sizeof(SheSlice));
    s->owner = src ? src->owner : NULL;
    s->offset = (src ? src->offset : 0) + lo;
    s->len = hi - lo;
    s->elem_size = src ? src->elem_size : 8;
    s->owner_is_list = src ? src->owner_is_list : 0;
    return s;
}

void *she_slice_elem_ptr(const SheSlice *s, int64_t idx, int64_t line) {
    if (!s || idx < 0 || idx >= s->len) {
        fprintf(stderr, "Runtime error: slice index %lld out of bounds (len %lld) at line %lld\n",
                (long long)idx, (long long)(s ? s->len : 0), (long long)line);
        exit(1);
    }
    int64_t real_idx = s->offset + idx;
    if (s->owner_is_list) {
        SheList *lst = (SheList *)s->owner;
        if (!lst || real_idx < 0 || real_idx >= lst->count) {
            fprintf(stderr, "Runtime error: slice backing list index %lld out of bounds (len %lld) at line %lld\n",
                    (long long)real_idx, (long long)(lst ? lst->count : 0), (long long)line);
            exit(1);
        }
        return lst->data + real_idx * s->elem_size;
    }
    return (uint8_t *)s->owner + real_idx * s->elem_size;
}

void she_print_str(const SheString *s) {
    if (s && s->data) {
        fwrite(s->data, 1, (size_t)s->length, stdout);
        fflush(stdout);
    }
}

void she_print_int(int64_t v) {
    printf("%lld", (long long)v);
}

void she_print_double(double v) {
    printf("%g", v);
}

void she_print_bool(int8_t v) {
    fputs(v ? "true" : "false", stdout);
}

void she_print_newline(void) {
    putchar('\n');
    fflush(stdout);
}

SheString *she_input(void) {
    size_t cap = 128;
    size_t len = 0;
    char *line = (char *)malloc(cap);
    if (!line) {
        return NULL;
    }
    int c;
    she_gc_enter_blocking();
    while ((c = fgetc(stdin)) != EOF) {
        if (len + 1 >= cap) {
            cap *= 2;
            char *nb = (char *)realloc(line, cap);
            if (!nb) {
                she_gc_leave_blocking();
                free(line);
                return NULL;
            }
            line = nb;
        }
        line[len++] = (char)c;
        if (c == '\n') {
            break;
        }
    }
    she_gc_leave_blocking();
    if (len == 0 && c == EOF) {
        free(line);
        return NULL;
    }
    while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
        len--;
    }
    SheString *res = she_str_from_cstr(line, (int64_t)len);
    free(line);
    return res;
}

int64_t she_parse_int_str(const SheString *s) {
    if (!s || !s->data) {
        return 0;
    }
    return strtoll(s->data, NULL, 10);
}

double she_parse_double_str(const SheString *s) {
    if (!s || !s->data) {
        return 0.0;
    }
    return strtod(s->data, NULL);
}

void she_exit(int64_t code) {
    exit((int)code);
}

void she_assert_fail(const SheString *file, int64_t line, const SheString *msg) {
    const char *f = (file && file->data) ? file->data : "<unknown>";
    if (msg && msg->data && msg->data[0] != '\0') {
        fprintf(stderr, "Assertion failed at %s:%lld: %s\n", f, (long long)line, msg->data);
    } else {
        fprintf(stderr, "Assertion failed at %s:%lld\n", f, (long long)line);
    }
    fflush(stderr);
    exit(1);
}

static int she_path_is_valid(const SheString *path) {
    if (!path || !path->data || path->length < 0) {
        return 0;
    }
    if (path->length > 0 && memchr(path->data, '\0', (size_t)path->length) != NULL) {
        return 0;
    }
    return 1;
}

int8_t she_fs_exists(const SheString *path) {
    if (!she_path_is_valid(path)) {
        return 0;
    }
    she_stat_t st;
    return she_stat_fn(path->data, &st) == 0 ? 1 : 0;
}

int64_t she_fs_mtime(const SheString *path) {
    if (!she_path_is_valid(path)) {
        return -1;
    }
    she_stat_t st;
    if (she_stat_fn(path->data, &st) != 0) {
        return -1;
    }
    return (int64_t)st.st_mtime;
}

int64_t she_time_now_ms(void) {
#ifdef _WIN32
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    uint64_t t = ((uint64_t)ft.dwHighDateTime << 32) | (uint64_t)ft.dwLowDateTime;
    return (int64_t)((t / 10000ULL) - 11644473600000ULL);
#else
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    return (int64_t)ts.tv_sec * 1000LL + (int64_t)(ts.tv_nsec / 1000000LL);
#endif
}

void she_time_sleep_ms(int64_t ms) {
    if (ms <= 0) {
        return;
    }
    if (g_sched.initialized && (g_sched.live_count > 1 || g_sched.ready_head != NULL || g_sched.sleep_head != NULL)) {
        SheFiber *cur = g_sched.current;
        cur->state = FIBER_BLOCKED;
        int64_t now = sched_now_ms();
        cur->sleep_until_ms = (ms > INT64_MAX - now) ? INT64_MAX : (now + ms);
        cur->next_sched = g_sched.sleep_head;
        g_sched.sleep_head = cur;
        sched_run_next();
        return;
    }
    she_gc_enter_blocking();
#ifdef _WIN32
    Sleep((DWORD)ms);
#else
    struct timespec ts;
    ts.tv_sec = ms / 1000LL;
    ts.tv_nsec = (ms % 1000LL) * 1000000LL;
    nanosleep(&ts, NULL);
#endif
    she_gc_leave_blocking();
}

void she_set_args(int32_t argc, char **argv) {
    g_she_argc = argc;
    g_she_argv = argv;
}

SheList *she_sys_args(void) {
    SheList *list = she_list_new((int64_t)sizeof(SheString *), 0);
    for (int32_t i = 0; i < g_she_argc; i++) {
        const char *arg = (g_she_argv && g_she_argv[i]) ? g_she_argv[i] : "";
        SheString *s = she_str_from_cstr(arg, (int64_t)strlen(arg));
        she_list_append(list, &s);
    }
    return list;
}

int64_t she_hash_str(const SheString *s) {
    uint64_t h = 14695981039346656037ULL ^ g_hash_seed;
    if (s && s->data) {
        const uint8_t *p = (const uint8_t *)s->data;
        int64_t len = s->length;
        int64_t i = 0;
        while (i + 8 <= len) {
            uint64_t w;
            memcpy(&w, p + i, 8);
            h ^= w;
            h *= 1099511628211ULL;
            i += 8;
        }
        while (i < len) {
            h ^= p[i++];
            h *= 1099511628211ULL;
        }
    }
    h ^= h >> 33;
    h *= 0xff51afd7ed558ccdULL;
    h ^= h >> 33;
    return (int64_t)(h & 0x7FFFFFFFFFFFFFFFULL);
}

#if defined(__wasi__)
int64_t she_net_listen(const SheString *host, int64_t port) { (void)host; (void)port; return -1; }
int64_t she_net_local_port(int64_t fd) { (void)fd; return -1; }
int64_t she_net_accept(int64_t listen_fd) { (void)listen_fd; return -1; }
int64_t she_net_connect(const SheString *host, int64_t port) { (void)host; (void)port; return -1; }
SheString *she_net_read(int64_t fd, int64_t max_bytes) { (void)fd; (void)max_bytes; return she_str_from_cstr("", 0); }
int64_t she_net_write(int64_t fd, const SheString *data) { (void)fd; (void)data; return -1; }
void she_net_close(int64_t fd) { (void)fd; }
int64_t she_udp_bind(const SheString *host, int64_t port) { (void)host; (void)port; return -1; }
int64_t she_udp_socket(void) { return -1; }
int64_t she_udp_send(int64_t fd, const SheString *host, int64_t port, const SheString *data) { (void)fd; (void)host; (void)port; (void)data; return -1; }
SheList *she_udp_recv(int64_t fd, int64_t max_bytes) { (void)fd; (void)max_bytes; return she_list_new(sizeof(SheString *), 0); }
#else
#ifdef _WIN32
static INIT_ONCE g_wsa_once = INIT_ONCE_STATIC_INIT;
static BOOL CALLBACK she_wsa_init_cb(PINIT_ONCE once, PVOID param, PVOID *ctx) {
    (void)once; (void)param; (void)ctx;
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
    return TRUE;
}
static inline void net_init_once(void) {
    InitOnceExecuteOnce(&g_wsa_once, she_wsa_init_cb, NULL, NULL);
}
static void net_set_nonblock(she_sock_t fd) {
    u_long mode = 1;
    ioctlsocket(fd, FIONBIO, &mode);
}
static inline bool net_is_wouldblock(void) {
    int e = WSAGetLastError();
    return e == WSAEWOULDBLOCK || e == WSAEINPROGRESS;
}
static inline bool net_is_eintr(void) {
    return WSAGetLastError() == WSAEINTR;
}
#else
static inline void net_init_once(void) {
    static bool sigpipe_ignored = false;
    if (!__atomic_load_n(&sigpipe_ignored, __ATOMIC_ACQUIRE)) {
        signal(SIGPIPE, SIG_IGN);
        __atomic_store_n(&sigpipe_ignored, true, __ATOMIC_RELEASE);
    }
}
static void net_set_nonblock(she_sock_t fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags >= 0) {
        fcntl(fd, F_SETFL, flags | O_NONBLOCK);
    }
}
static inline bool net_is_wouldblock(void) {
    return errno == EAGAIN || errno == EWOULDBLOCK || errno == EINPROGRESS;
}
static inline bool net_is_eintr(void) {
    return errno == EINTR;
}
#endif

static bool she_str_has_nul(const SheString *s) {
    if (!s || !s->data || s->length <= 0) {
        return false;
    }
    return memchr(s->data, '\0', (size_t)s->length) != NULL;
}

static void net_wait_fd(she_sock_t fd, short events) {
    if (g_sched.initialized) {
        SheFiber *cur = g_sched.current;
        cur->state = FIBER_BLOCKED;
        cur->wait_fd = fd;
        cur->wait_events = events;
        cur->next_sched = g_sched.io_head;
        g_sched.io_head = cur;
        sched_run_next();
        return;
    }
    she_pollfd_t pfd;
    pfd.fd = fd;
    pfd.events = events;
    pfd.revents = 0;
    for (;;) {
        bool has_other_threads = (__atomic_load_n(&g_active_threads, __ATOMIC_ACQUIRE) > 1);
        int timeout_ms = has_other_threads ? 50 : -1;
        she_gc_enter_blocking();
        int rc = she_poll(&pfd, 1, timeout_ms);
        she_gc_leave_blocking();
        if (rc != 0) {
            break;
        }
        int stype = 0;
        socklen_t slen = sizeof(stype);
        if (getsockopt(fd, SOL_SOCKET, SO_TYPE, (char *)&stype, &slen) != 0) {
            break;
        }
    }
}

int64_t she_net_listen(const SheString *host, int64_t port) {
    if (port < 0 || port > 65535 || she_str_has_nul(host)) {
        return -1;
    }
    net_init_once();
    she_sock_t fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd == SHE_INVALID_SOCK) {
        return -1;
    }
    int opt = 1;
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, (const char *)&opt, sizeof(opt));

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons((uint16_t)port);
    if (host && host->data && host->length > 0 && strcmp(host->data, "0.0.0.0") != 0) {
        const char *bind_ip = (strcmp(host->data, "localhost") == 0) ? "127.0.0.1" : host->data;
        if (inet_pton(AF_INET, bind_ip, &addr.sin_addr) != 1) {
            she_closesocket(fd);
            return -1;
        }
    } else {
        addr.sin_addr.s_addr = htonl(INADDR_ANY);
    }

    if (bind(fd, (struct sockaddr *)&addr, sizeof(addr)) != 0) {
        she_closesocket(fd);
        return -1;
    }
    if (listen(fd, 128) != 0) {
        she_closesocket(fd);
        return -1;
    }
    net_set_nonblock(fd);
    return (int64_t)fd;
}

int64_t she_net_listen_port(int64_t listen_fd) {
    struct sockaddr_in addr;
    socklen_t len = sizeof(addr);
    memset(&addr, 0, sizeof(addr));
    if (getsockname((she_sock_t)listen_fd, (struct sockaddr *)&addr, &len) != 0) {
        return -1;
    }
    return (int64_t)ntohs(addr.sin_port);
}

int64_t she_net_accept(int64_t listen_fd) {
    for (;;) {
        she_sock_t cfd = accept((she_sock_t)listen_fd, NULL, NULL);
        if (cfd != SHE_INVALID_SOCK) {
            net_set_nonblock(cfd);
            return (int64_t)cfd;
        }
        if (net_is_wouldblock()) {
            net_wait_fd((she_sock_t)listen_fd, POLLIN);
            continue;
        }
        if (net_is_eintr()) {
            continue;
        }
        return -1;
    }
}

int64_t she_net_connect(const SheString *host, int64_t port) {
    if (!host || !host->data || host->length <= 0 || she_str_has_nul(host) || port < 0 || port > 65535) {
        return -1;
    }
    net_init_once();
    struct addrinfo hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;

    char port_buf[16];
    snprintf(port_buf, sizeof(port_buf), "%lld", (long long)port);
    struct addrinfo *res = NULL;
    she_gc_enter_blocking();
    int gai_rc = getaddrinfo(host->data, port_buf, &hints, &res);
    she_gc_leave_blocking();
    if (gai_rc != 0 || !res) {
        return -1;
    }

    she_sock_t fd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (fd == SHE_INVALID_SOCK) {
        freeaddrinfo(res);
        return -1;
    }
    net_set_nonblock(fd);

    int rc = connect(fd, res->ai_addr, (int)res->ai_addrlen);
    freeaddrinfo(res);
    if (rc == 0) {
        return (int64_t)fd;
    }
    if (!net_is_wouldblock()) {
        she_closesocket(fd);
        return -1;
    }
    net_wait_fd(fd, POLLOUT);
    int err = 0;
    socklen_t elen = sizeof(err);
    if (getsockopt(fd, SOL_SOCKET, SO_ERROR, (char *)&err, &elen) != 0 || err != 0) {
        she_closesocket(fd);
        return -1;
    }
    return (int64_t)fd;
}

static inline bool she_valid_fd(int64_t fd) {
#ifdef _WIN32
    return fd >= 0;
#else
    return fd >= 0 && fd <= (int64_t)INT_MAX;
#endif
}

SheString *she_net_read(int64_t fd, int64_t max_bytes) {
    if (!she_valid_fd(fd) || max_bytes <= 0) {
        return she_str_from_cstr("", 0);
    }
    if (max_bytes > 67108864) {
        max_bytes = 67108864;
    }
    char *buf = (char *)malloc((size_t)max_bytes);
    if (!buf) {
        return she_str_from_cstr("", 0);
    }
    for (;;) {
#ifdef _WIN32
        int n = recv((she_sock_t)fd, buf, (int)max_bytes, 0);
#else
        ssize_t n = recv((she_sock_t)fd, buf, (size_t)max_bytes, 0);
#endif
        if (n > 0) {
            SheString *s = she_str_from_cstr(buf, (int64_t)n);
            free(buf);
            return s;
        }
        if (n == 0) {
            free(buf);
            return she_str_from_cstr("", 0);
        }
        if (net_is_wouldblock()) {
            net_wait_fd((she_sock_t)fd, POLLIN);
            continue;
        }
        if (net_is_eintr()) {
            continue;
        }
        free(buf);
        return she_str_from_cstr("", 0);
    }
}

int64_t she_net_write(int64_t fd, const SheString *data) {
    if (!she_valid_fd(fd)) {
        return -1;
    }
    if (!data || !data->data || data->length <= 0) {
        return 0;
    }
#ifdef MSG_NOSIGNAL
    int flags = MSG_NOSIGNAL;
#else
    int flags = 0;
#endif
    int64_t total = 0;
    while (total < data->length) {
        int64_t rem = data->length - total;
        if (rem > 1073741824) rem = 1073741824;
#ifdef _WIN32
        int n = send((she_sock_t)fd, data->data + total, (int)rem, flags);
#else
        ssize_t n = send((she_sock_t)fd, data->data + total, (size_t)rem, flags);
#endif
        if (n > 0) {
            total += (int64_t)n;
            continue;
        }
        if (n < 0 && net_is_wouldblock()) {
            net_wait_fd((she_sock_t)fd, POLLOUT);
            continue;
        }
        if (n < 0 && net_is_eintr()) {
            continue;
        }
        return -1;
    }
    return total;
}

void she_net_close(int64_t fd) {
    if (she_valid_fd(fd)) {
#ifdef _WIN32
        shutdown((she_sock_t)fd, SD_BOTH);
#else
        shutdown((she_sock_t)fd, SHUT_RDWR);
#endif
        if (g_sched.initialized && g_sched.io_head != NULL) {
            SheFiber **prev = &g_sched.io_head;
            SheFiber *cur = g_sched.io_head;
            while (cur != NULL) {
                SheFiber *next = cur->next_sched;
                if (cur->wait_fd == (she_sock_t)fd) {
                    *prev = next;
                    cur->next_sched = NULL;
                    cur->wait_fd = SHE_INVALID_SOCK;
                    cur->wait_events = 0;
                    sched_push_ready(cur);
                } else {
                    prev = &cur->next_sched;
                }
                cur = next;
            }
        }
        she_closesocket((she_sock_t)fd);
    }
}

void she_net_wait_fd(int64_t fd, int64_t want_write) {
    if (!she_valid_fd(fd)) return;
    net_wait_fd((she_sock_t)fd, want_write ? POLLOUT : POLLIN);
}

int64_t she_udp_bind(const SheString *host, int64_t port) {
    if (port < 0 || port > 65535 || she_str_has_nul(host)) {
        return -1;
    }
    net_init_once();
    she_sock_t fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd == SHE_INVALID_SOCK) {
        return -1;
    }
    int yes = 1;
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, (const char *)&yes, sizeof(yes));
    net_set_nonblock(fd);

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons((uint16_t)port);
    if (host && host->data && host->length > 0 && strcmp(host->data, "0.0.0.0") != 0) {
        const char *bind_ip = (strcmp(host->data, "localhost") == 0) ? "127.0.0.1" : host->data;
        if (inet_pton(AF_INET, bind_ip, &addr.sin_addr) != 1) {
            she_closesocket(fd);
            return -1;
        }
    } else {
        addr.sin_addr.s_addr = htonl(INADDR_ANY);
    }
    if (bind(fd, (struct sockaddr *)&addr, sizeof(addr)) != 0) {
        she_closesocket(fd);
        return -1;
    }
    return (int64_t)fd;
}

int64_t she_udp_open(void) {
    net_init_once();
    she_sock_t fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd == SHE_INVALID_SOCK) {
        return -1;
    }
    net_set_nonblock(fd);
    return (int64_t)fd;
}

int64_t she_udp_send(int64_t fd, const SheString *host, int64_t port, const SheString *data) {
    if (!she_valid_fd(fd) || !host || !host->data || she_str_has_nul(host) || port < 0 || port > 65535 || !data || !data->data || data->length < 0) {
        return -1;
    }
    struct addrinfo hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_DGRAM;
    char port_buf[16];
    snprintf(port_buf, sizeof(port_buf), "%lld", (long long)port);
    struct addrinfo *res = NULL;
    she_gc_enter_blocking();
    int gai_rc = getaddrinfo(host->data, port_buf, &hints, &res);
    she_gc_leave_blocking();
    if (gai_rc != 0 || !res) {
        return -1;
    }
    for (;;) {
#ifdef _WIN32
        int n = sendto((she_sock_t)fd, data->data, (int)data->length, 0, res->ai_addr, (int)res->ai_addrlen);
#else
        ssize_t n = sendto((she_sock_t)fd, data->data, (size_t)data->length, 0, res->ai_addr, res->ai_addrlen);
#endif
        if (n >= 0) {
            freeaddrinfo(res);
            return (int64_t)n;
        }
        if (net_is_wouldblock()) {
            net_wait_fd((she_sock_t)fd, POLLOUT);
            continue;
        }
        if (net_is_eintr()) {
            continue;
        }
        freeaddrinfo(res);
        return -1;
    }
}

SheList *she_udp_recv(int64_t fd, int64_t max_bytes) {
    SheList *list = she_list_new((int64_t)sizeof(SheString *), 0);
    if (!she_valid_fd(fd) || max_bytes <= 0) {
        return list;
    }
    if (max_bytes > 67108864) {
        max_bytes = 67108864;
    }
    char *buf = (char *)malloc((size_t)max_bytes);
    if (!buf) {
        return list;
    }
    struct sockaddr_in peer;
    socklen_t plen = sizeof(peer);
    for (;;) {
#ifdef _WIN32
        int n = recvfrom((she_sock_t)fd, buf, (int)max_bytes, 0, (struct sockaddr *)&peer, &plen);
#else
        ssize_t n = recvfrom((she_sock_t)fd, buf, (size_t)max_bytes, 0, (struct sockaddr *)&peer, &plen);
#endif
        if (n >= 0) {
            char ip[INET_ADDRSTRLEN];
            ip[0] = '\0';
            inet_ntop(AF_INET, &peer.sin_addr, ip, sizeof(ip));
            char pbuf[16];
            snprintf(pbuf, sizeof(pbuf), "%u", (unsigned)ntohs(peer.sin_port));
            SheString *sdata = she_str_from_cstr(buf, (int64_t)n);
            SheString *shost = she_str_from_cstr(ip, (int64_t)strlen(ip));
            SheString *sport = she_str_from_cstr(pbuf, (int64_t)strlen(pbuf));
            she_list_append(list, &sdata);
            she_list_append(list, &shost);
            she_list_append(list, &sport);
            free(buf);
            return list;
        }
        if (net_is_wouldblock()) {
            net_wait_fd((she_sock_t)fd, POLLIN);
            plen = sizeof(peer);
            continue;
        }
        if (net_is_eintr()) {
            plen = sizeof(peer);
            continue;
        }
        free(buf);
        return list;
    }
}
#endif

/* ---- OS helpers ---- */

typedef struct FmtBuf {
    char *data;
    size_t len;
    size_t cap;
} FmtBuf;

static void fmt_buf_append(FmtBuf *b, const char *s, size_t n) {
    if (n == 0) return;
    if (b->len + n + 1 > b->cap) {
        size_t new_cap = b->cap == 0 ? 256 : b->cap * 2;
        while (b->len + n + 1 > new_cap) new_cap *= 2;
        b->data = (char *)she_xrealloc(b->data, new_cap);
        b->cap = new_cap;
    }
    memcpy(b->data + b->len, s, n);
    b->len += n;
}

#ifdef _WIN32
static __declspec(thread) int64_t g_os_last_code = 0;
#else
static _Thread_local int64_t g_os_last_code = 0;
#endif

int8_t she_os_setenv(const SheString *name, const SheString *val) {
    if (!she_path_is_valid(name) || name->length == 0 || !she_path_is_valid(val)) {
        return 0;
    }
    she_gc_sync_ensure();
    she_mutex_lock(&g_env_lock);
#ifdef _WIN32
    int rc = _putenv_s(name->data, val->data);
#else
    int rc = setenv(name->data, val->data, 1);
#endif
    she_mutex_unlock(&g_env_lock);
    return rc == 0 ? 1 : 0;
}

SheString *she_os_cwd(void) {
    char buf[4096];
#ifdef _WIN32
    if (_getcwd(buf, (int)sizeof(buf)) == NULL) {
        return she_str_from_cstr("", 0);
    }
#else
    if (getcwd(buf, sizeof(buf)) == NULL) {
        return she_str_from_cstr("", 0);
    }
#endif
    return she_str_from_cstr(buf, (int64_t)strlen(buf));
}

int8_t she_os_chdir(const SheString *path) {
    if (!she_path_is_valid(path)) {
        return 0;
    }
#ifdef _WIN32
    return _chdir(path->data) == 0 ? 1 : 0;
#else
    return chdir(path->data) == 0 ? 1 : 0;
#endif
}

int8_t she_os_mkdir(const SheString *path) {
    if (!she_path_is_valid(path)) {
        return 0;
    }
#ifdef _WIN32
    return _mkdir(path->data) == 0 ? 1 : 0;
#else
    return mkdir(path->data, 0755) == 0 ? 1 : 0;
#endif
}

int32_t she_os_remove(const char *path) {
    if (!path || path[0] == '\0') {
        return 0;
    }
#ifdef _WIN32
    DWORD attrs = GetFileAttributesA(path);
    if (attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY)) {
        return _rmdir(path) == 0 ? 1 : 0;
    }
    return remove(path) == 0 ? 1 : 0;
#else
    return remove(path) == 0 ? 1 : 0;
#endif
}

SheList *she_os_listdir(const SheString *path) {
    SheList *list = she_list_new((int64_t)sizeof(SheString *), 0);
    if (!she_path_is_valid(path)) {
        return list;
    }
#ifdef _WIN32
    size_t plen = strlen(path->data);
    char *pattern = (char *)she_xmalloc(plen + 4);
    memcpy(pattern, path->data, plen);
    if (plen > 0 && (pattern[plen - 1] == '/' || pattern[plen - 1] == '\\')) {
        memcpy(pattern + plen, "*", 2);
    } else {
        memcpy(pattern + plen, "\\*", 3);
    }
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA(pattern, &fd);
    free(pattern);
    if (h == INVALID_HANDLE_VALUE) {
        return list;
    }
    do {
        if (strcmp(fd.cFileName, ".") == 0 || strcmp(fd.cFileName, "..") == 0) {
            continue;
        }
        SheString *s = she_str_from_cstr(fd.cFileName, (int64_t)strlen(fd.cFileName));
        she_list_append(list, &s);
    } while (FindNextFileA(h, &fd));
    FindClose(h);
#else
    DIR *d = opendir(path->data);
    if (!d) {
        return list;
    }
    struct dirent *ent;
    while ((ent = readdir(d)) != NULL) {
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0) {
            continue;
        }
        SheString *s = she_str_from_cstr(ent->d_name, (int64_t)strlen(ent->d_name));
        she_list_append(list, &s);
    }
    closedir(d);
#endif
    return list;
}

int8_t she_os_is_dir(const SheString *path) {
    if (!she_path_is_valid(path)) {
        return 0;
    }
    she_stat_t st;
    if (she_stat_fn(path->data, &st) != 0) {
        return 0;
    }
#ifdef _WIN32
    return (st.st_mode & _S_IFDIR) != 0 ? 1 : 0;
#else
    return S_ISDIR(st.st_mode) ? 1 : 0;
#endif
}

int8_t she_os_is_file(const SheString *path) {
    if (!she_path_is_valid(path)) {
        return 0;
    }
    she_stat_t st;
    if (she_stat_fn(path->data, &st) != 0) {
        return 0;
    }
#ifdef _WIN32
    return (st.st_mode & _S_IFREG) != 0 ? 1 : 0;
#else
    return S_ISREG(st.st_mode) ? 1 : 0;
#endif
}

const char *she_os_realpath(const char *path) {
    if (!path || path[0] == '\0') {
        return "";
    }
#ifdef _WIN32
    char buf[4096];
    if (!_fullpath(buf, path, sizeof(buf))) {
        return "";
    }
    size_t len = strlen(buf);
    char *out = (char *)she_alloc_atomic((int64_t)(len + 1));
    memcpy(out, buf, len + 1);
    return out;
#else
    char *res = realpath(path, NULL);
    if (!res) {
        return "";
    }
    size_t len = strlen(res);
    char *out = (char *)she_alloc_atomic((int64_t)(len + 1));
    memcpy(out, res, len + 1);
    free(res);
    return out;
#endif
}

const char *she_os_mkdtemp(const char *tmpl) {
    if (!tmpl || tmpl[0] == '\0') {
        return "";
    }
    size_t len = strlen(tmpl);
    char *buf = (char *)she_alloc_atomic((int64_t)(len + 1));
    memcpy(buf, tmpl, len + 1);
#ifdef _WIN32
    static const char k_alnum[] = "abcdefghijklmnopqrstuvwxyz0123456789";
    if (len < 6 || memcmp(buf + len - 6, "XXXXXX", 6) != 0) {
        return "";
    }
    for (int attempt = 0; attempt < 64; attempt++) {
        for (int i = 0; i < 6; i++) {
            unsigned int r = 0;
            rand_s(&r);
            buf[len - 6 + i] = k_alnum[r % (sizeof(k_alnum) - 1)];
        }
        if (_mkdir(buf) == 0) {
            return buf;
        }
        if (errno != EEXIST) {
            return "";
        }
    }
    return "";
#elif defined(__wasi__)
    return "";
#else
#if defined(__APPLE__)
    extern char *mkdtemp(char *);
#endif
    char *res = mkdtemp(buf);
    if (!res) {
        return "";
    }
    return res;
#endif
}

int64_t she_os_pid(void) {
#ifdef _WIN32
    return (int64_t)_getpid();
#else
    return (int64_t)getpid();
#endif
}

SheString *she_os_platform(void) {
#if defined(__APPLE__)
    return she_str_from_cstr("macos", 5);
#elif defined(__linux__)
    return she_str_from_cstr("linux", 5);
#elif defined(_WIN32)
    return she_str_from_cstr("windows", 7);
#elif defined(__EMSCRIPTEN__)
    return she_str_from_cstr("emscripten", 10);
#elif defined(__wasi__)
    return she_str_from_cstr("wasi", 4);
#else
    return she_str_from_cstr("unknown", 7);
#endif
}

SheString *she_os_arch(void) {
#if defined(__aarch64__) || defined(_M_ARM64)
    return she_str_from_cstr("arm64", 5);
#elif defined(__x86_64__) || defined(_M_X64)
    return she_str_from_cstr("x86_64", 6);
#elif defined(__wasm32__) || defined(__wasm__)
    return she_str_from_cstr("wasm32", 6);
#else
    return she_str_from_cstr("unknown", 7);
#endif
}

int64_t she_os_exec(const SheString *cmd) {
    if (!she_path_is_valid(cmd)) {
        return -1;
    }
#if defined(__wasi__)
    return -1;
#elif defined(_WIN32)
    she_gc_enter_blocking();
    int st;
    if (cmd->data[0] == '"') {
        size_t clen = strlen(cmd->data);
        char *wrapped = (char *)malloc(clen + 3);
        if (!wrapped) {
            she_gc_leave_blocking();
            return -1;
        }
        wrapped[0] = '"';
        memcpy(wrapped + 1, cmd->data, clen);
        wrapped[clen + 1] = '"';
        wrapped[clen + 2] = '\0';
        st = system(wrapped);
        free(wrapped);
    } else {
        st = system(cmd->data);
    }
    she_gc_leave_blocking();
    if (st < 0) {
        return -1;
    }
    return (int64_t)st;
#else
    char *argv[] = { (char *)"sh", (char *)"-c", (char *)cmd->data, NULL };
    pid_t pid = -1;
    she_gc_sync_ensure();
    she_mutex_lock(&g_env_lock);
    int spawn_rc = posix_spawn(&pid, "/bin/sh", NULL, NULL, argv, environ);
    she_mutex_unlock(&g_env_lock);
    if (spawn_rc != 0) {
        return -1;
    }
    int st = 0;
    she_gc_enter_blocking();
    pid_t w = waitpid(pid, &st, 0);
    she_gc_leave_blocking();
    if (w < 0) {
        return -1;
    }
    if (WIFEXITED(st)) {
        return (int64_t)WEXITSTATUS(st);
    }
    return -1;
#endif
}

SheString *she_os_exec_capture(const SheString *cmd) {
    if (!she_path_is_valid(cmd)) {
        g_os_last_code = -1;
        return she_str_from_cstr("", 0);
    }
#if defined(__wasi__)
    g_os_last_code = -1;
    return she_str_from_cstr("", 0);
#else
    she_gc_sync_ensure();
    she_mutex_lock(&g_env_lock);
#ifdef _WIN32
    FILE *fp = _popen(cmd->data, "rb");
#else
    FILE *fp = popen(cmd->data, "r");
#endif
    she_mutex_unlock(&g_env_lock);
    if (!fp) {
        g_os_last_code = -1;
        return she_str_from_cstr("", 0);
    }
    FmtBuf b = {0};
    char chunk[4096];
    size_t got = 0;
    she_gc_enter_blocking();
    while ((got = fread(chunk, 1, sizeof(chunk), fp)) > 0) {
        if (b.len < 67108864) {
            fmt_buf_append(&b, chunk, got);
        }
    }
#ifdef _WIN32
    int st = _pclose(fp);
    she_gc_leave_blocking();
    g_os_last_code = (int64_t)st;
#else
    int st = pclose(fp);
    she_gc_leave_blocking();
    if (st >= 0 && WIFEXITED(st)) {
        g_os_last_code = (int64_t)WEXITSTATUS(st);
    } else {
        g_os_last_code = -1;
    }
#endif
    SheString *res = she_str_from_cstr(b.data ? b.data : "", (int64_t)b.len);
    free(b.data);
    return res;
#endif
}

int64_t she_os_last_exit_code(void) {
    return g_os_last_code;
}

static void she_thread_run_common(void *arg) {
    volatile int stack_anchor = 0;
    SheThreadRecord *rec = (SheThreadRecord *)she_xcalloc(1, sizeof(SheThreadRecord));
    rec->stack_bottom = (void *)&stack_anchor;
    rec->sched = &g_sched;
    t_thread_rec = rec;

    she_gc_sync_ensure();
    she_mutex_lock(&g_gc_lock);
    rec->next = g_threads;
    g_threads = rec;
    while (g_gc_requested) {
        gc_safepoint_locked();
    }
    she_mutex_unlock(&g_gc_lock);

    SheThreadArg *ta = (SheThreadArg *)arg;
    SheClosure *c = ta->closure;
    if (c && c->fn_ptr) {
        void (*fn)(void *) = (void (*)(void *))c->fn_ptr;
        fn(c->env_ptr);
    }
    ta->closure = NULL;

    if (g_sched.initialized) {
        she_mutex_lock(&g_gc_lock);
        for (SheWaitQ *wq = g_waitqs; wq != NULL; wq = wq->next) {
            she_mutex_lock(&wq->mu);
            SheFiber **prev = &wq->head;
            SheFiber *cur = wq->head;
            SheFiber *last_kept = NULL;
            while (cur != NULL) {
                SheFiber *nxt = cur->next_sched;
                if (cur->owner_sched == &g_sched) {
                    *prev = nxt;
                    cur->next_sched = NULL;
                } else {
                    last_kept = cur;
                    prev = &cur->next_sched;
                }
                cur = nxt;
            }
            wq->tail = last_kept;
            she_mutex_unlock(&wq->mu);
        }
        she_mutex_unlock(&g_gc_lock);

        SheFiber *f = g_sched.all_head;
        while (f != NULL) {
            SheFiber *nxt = f->next_all;
            if (f != &g_sched.main_fiber) {
                she_fiber_free_stack(f->stack_base);
                free(f);
            }
            f = nxt;
        }
        for (int i = 0; i < g_sched.free_stack_count; i++) {
            she_fiber_free_stack(g_sched.free_stacks[i]);
        }
        free(g_sched.by_id);
        memset(&g_sched, 0, sizeof(g_sched));
    }

    she_mutex_lock(&g_gc_lock);
    while (g_gc_requested) {
        gc_safepoint_locked();
    }
    SheThreadRecord **pp = &g_threads;
    while (*pp != NULL) {
        if (*pp == rec) {
            *pp = rec->next;
            break;
        }
        pp = &(*pp)->next;
    }
    __atomic_sub_fetch(&g_active_threads, 1, __ATOMIC_RELEASE);
    for (SheThreadRecord *tr = g_threads; tr != NULL; tr = tr->next) {
        if (tr->sched && tr->sched->initialized) {
            she_mutex_lock(&tr->sched->remote_mu);
            she_cond_broadcast(&tr->sched->remote_cv);
            she_mutex_unlock(&tr->sched->remote_mu);
        }
    }
    she_cond_signal(&g_gc_req_cv);
    she_mutex_unlock(&g_gc_lock);
    t_thread_rec = NULL;
    free(rec);
}

#ifdef _WIN32
static DWORD WINAPI she_thread_entry(LPVOID arg) {
    she_thread_run_common(arg);
    return 0;
}
#else
static void *she_thread_entry(void *arg) {
    she_thread_run_common(arg);
    return NULL;
}
#endif

int64_t she_thread_spawn(void *closure_ptr) {
    volatile int stack_anchor = 0;
    volatile void *rooted_closure = closure_ptr;
    if (t_thread_rec == NULL) {
        void *sb = she_current_stack_bottom();
        she_gc_init(sb != NULL ? sb : (void *)&stack_anchor);
    }
    __atomic_store_n(&g_multithreaded, true, __ATOMIC_RELEASE);
    she_gc_sync_ensure();
    SheThreadArg *ta = (SheThreadArg *)she_xmalloc(sizeof(SheThreadArg));
    ta->joined = false;
    she_mutex_lock(&g_gc_lock);
    while (g_gc_requested) {
        gc_safepoint_locked();
    }
    ta->closure = (SheClosure *)rooted_closure;
    ta->next = g_thread_args;
    g_thread_args = ta;
    __atomic_add_fetch(&g_active_threads, 1, __ATOMIC_RELEASE);
    she_mutex_unlock(&g_gc_lock);
#ifdef _WIN32
    ta->tid = CreateThread(NULL, 4 * 1024 * 1024, she_thread_entry, ta, 0, NULL);
    bool failed = (ta->tid == NULL);
#elif defined(__wasi__)
    bool failed = true;
#else
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 4 * 1024 * 1024);
    int rc = pthread_create(&ta->tid, &attr, she_thread_entry, ta);
    pthread_attr_destroy(&attr);
    bool failed = (rc != 0);
#endif
    if (failed) {
        she_mutex_lock(&g_gc_lock);
        SheThreadArg **pp = &g_thread_args;
        while (*pp != NULL) {
            if (*pp == ta) { *pp = ta->next; break; }
            pp = &(*pp)->next;
        }
        g_active_threads--;
        she_cond_signal(&g_gc_req_cv);
        she_mutex_unlock(&g_gc_lock);
        free(ta);
        return 0;
    }
    return (int64_t)(intptr_t)ta;
}

void she_thread_join(int64_t handle) {
    if (handle == 0) {
        return;
    }
    SheThreadArg *ta = (SheThreadArg *)(intptr_t)handle;
    she_gc_sync_ensure();
    she_mutex_lock(&g_gc_lock);
    while (g_gc_requested) {
        gc_safepoint_locked();
    }
    bool found = false;
    for (SheThreadArg *p = g_thread_args; p != NULL; p = p->next) {
        if (p == ta) {
            if (!p->joined) {
                p->joined = true;
                found = true;
            }
            break;
        }
    }
    she_mutex_unlock(&g_gc_lock);
    if (!found) {
        return;
    }
    she_gc_enter_blocking();
#ifdef _WIN32
    WaitForSingleObject(ta->tid, INFINITE);
    CloseHandle(ta->tid);
#elif defined(__wasi__)
    (void)ta;
#else
    pthread_join(ta->tid, NULL);
#endif
    she_gc_leave_blocking();
    she_mutex_lock(&g_gc_lock);
    SheThreadArg **pp = &g_thread_args;
    while (*pp != NULL) {
        if (*pp == ta) { *pp = ta->next; break; }
        pp = &(*pp)->next;
    }
    she_mutex_unlock(&g_gc_lock);
    free(ta);
}

int64_t she_sync_mutex_new(void) {
    SheSyncMutexNode *node = (SheSyncMutexNode *)she_xmalloc(sizeof(SheSyncMutexNode));
#ifdef _WIN32
    InitializeCriticalSection(&node->mutex);
#elif defined(__wasi__)
    node->mutex = 0;
#else
    pthread_mutexattr_t attr;
    pthread_mutexattr_init(&attr);
    pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
    pthread_mutex_init(&node->mutex, &attr);
    pthread_mutexattr_destroy(&attr);
#endif
    gc_lock();
    node->next = g_sync_mutexes;
    g_sync_mutexes = node;
    gc_unlock();
    return (int64_t)(intptr_t)&node->mutex;
}

void she_sync_mutex_lock(int64_t handle) {
    if (handle == 0) {
        return;
    }
#ifdef _WIN32
    CRITICAL_SECTION *m = (CRITICAL_SECTION *)(intptr_t)handle;
    she_gc_enter_blocking();
    EnterCriticalSection(m);
    she_gc_leave_blocking();
#else
    pthread_mutex_t *m = (pthread_mutex_t *)(intptr_t)handle;
    she_gc_enter_blocking();
    pthread_mutex_lock(m);
    she_gc_leave_blocking();
#endif
}

void she_sync_mutex_unlock(int64_t handle) {
    if (handle == 0) {
        return;
    }
#ifdef _WIN32
    CRITICAL_SECTION *m = (CRITICAL_SECTION *)(intptr_t)handle;
    LeaveCriticalSection(m);
#else
    pthread_mutex_t *m = (pthread_mutex_t *)(intptr_t)handle;
    pthread_mutex_unlock(m);
#endif
}

int64_t she_stdout_isatty(void) {
#ifdef _WIN32
    return _isatty(_fileno(stdout)) ? 1 : 0;
#else
    return isatty(1) ? 1 : 0;
#endif
}

int8_t she_stderr_isatty(void) {
#ifdef _WIN32
    return _isatty(_fileno(stderr)) ? 1 : 0;
#else
    return isatty(2) ? 1 : 0;
#endif
}

void she_eprint(const SheString *s) {
    if (s && s->data) {
        fwrite(s->data, 1, (size_t)s->length, stderr);
        fflush(stderr);
    }
}

int64_t she_dl_open(const char *path) {
    if (!path) return 0;
#ifdef _WIN32
    HMODULE h = LoadLibraryA(path);
    return (int64_t)(uintptr_t)h;
#elif defined(__wasi__)
    return 0;
#else
    void *h = dlopen(path, RTLD_NOW | RTLD_LOCAL);
    return (int64_t)(uintptr_t)h;
#endif
}

int64_t she_dl_sym(int64_t handle, const char *name) {
    if (handle == 0 || !name) return 0;
#ifdef _WIN32
    FARPROC p = GetProcAddress((HMODULE)(uintptr_t)handle, name);
    return (int64_t)(uintptr_t)p;
#elif defined(__wasi__)
    return 0;
#else
    void *p = dlsym((void *)(uintptr_t)handle, name);
    return (int64_t)(uintptr_t)p;
#endif
}

void she_dl_close(int64_t handle) {
    if (handle == 0) return;
#ifdef _WIN32
    FreeLibrary((HMODULE)(uintptr_t)handle);
#elif defined(__wasi__)
    (void)handle;
#else
    dlclose((void *)(uintptr_t)handle);
#endif
}

const char *she_dl_error(void) {
#if defined(_WIN32) || defined(__wasi__)
    return "";
#else
    const char *e = dlerror();
    return e ? e : "";
#endif
}

int64_t she_dl_call1(int64_t fn_addr, void *arg0) {
    if (fn_addr == 0) return 0;
    typedef int64_t (*SheDlFn1)(void *, void *);
    SheDlFn1 f = (SheDlFn1)(uintptr_t)fn_addr;
    return f(NULL, arg0);
}

int64_t she_dl_call_c0(int64_t fn_addr) {
    if (fn_addr == 0) return 0;
    typedef int64_t (*Fn)(void);
    return ((Fn)(uintptr_t)fn_addr)();
}

int64_t she_dl_call_c1(int64_t fn_addr, int64_t a0) {
    if (fn_addr == 0) return 0;
    typedef int64_t (*Fn)(int64_t);
    return ((Fn)(uintptr_t)fn_addr)(a0);
}

int64_t she_dl_call_c2(int64_t fn_addr, int64_t a0, int64_t a1) {
    if (fn_addr == 0) return 0;
    typedef int64_t (*Fn)(int64_t, int64_t);
    return ((Fn)(uintptr_t)fn_addr)(a0, a1);
}

int64_t she_dl_call_c3(int64_t fn_addr, int64_t a0, int64_t a1, int64_t a2) {
    if (fn_addr == 0) return 0;
    typedef int64_t (*Fn)(int64_t, int64_t, int64_t);
    return ((Fn)(uintptr_t)fn_addr)(a0, a1, a2);
}

int64_t she_dl_call_c4(int64_t fn_addr, int64_t a0, int64_t a1, int64_t a2, int64_t a3) {
    if (fn_addr == 0) return 0;
    typedef int64_t (*Fn)(int64_t, int64_t, int64_t, int64_t);
    return ((Fn)(uintptr_t)fn_addr)(a0, a1, a2, a3);
}

/* ---- Streaming I/O & CSPRNG helpers ---- */

void *she_io_std_handle(int64_t which) {
    if (which == 0) return (void *)stdin;
    if (which == 1) return (void *)stdout;
    if (which == 2) return (void *)stderr;
    return NULL;
}

int64_t she_crypto_random_bytes(uint8_t *buf, int64_t len) {
    if (!buf || len < 0) return -1;
    if (len == 0) return 0;
#if defined(_WIN32)
    /* Fallback to rand_s if BCrypt is not linked */
    for (int64_t i = 0; i < len; i += 4) {
        unsigned int r = 0;
        if (rand_s(&r) != 0) return -1;
        for (int64_t j = 0; j < 4 && i + j < len; j++) {
            buf[i + j] = (uint8_t)((r >> (j * 8)) & 0xFF);
        }
    }
    return 0;
#else
    FILE *f = fopen("/dev/urandom", "rb");
    if (!f) return -1;
    size_t got = fread(buf, 1, (size_t)len, f);
    fclose(f);
    return (int64_t)got == len ? 0 : -1;
#endif
}

/* ---- Debug formatting helpers ---- */

SheString *she_str_debug_quote(const SheString *s) {
    if (!s || !s->data) return she_str_from_cstr("\"\"", 2);
    FmtBuf b = {NULL, 0, 0};
    fmt_buf_append(&b, "\"", 1);
    for (int64_t i = 0; i < s->length; i++) {
        unsigned char c = (unsigned char)s->data[i];
        if (c == '\\') fmt_buf_append(&b, "\\\\", 2);
        else if (c == '"') fmt_buf_append(&b, "\\\"", 2);
        else if (c == '\n') fmt_buf_append(&b, "\\n", 2);
        else if (c == '\r') fmt_buf_append(&b, "\\r", 2);
        else if (c == '\t') fmt_buf_append(&b, "\\t", 2);
        else fmt_buf_append(&b, (const char *)&c, 1);
    }
    fmt_buf_append(&b, "\"", 1);
    SheString *res = she_str_from_cstr(b.data, (int64_t)b.len);
    free(b.data);
    return res;
}

SheString *she_str_indent(int64_t depth) {
    if (depth < 0) depth = 0;
    if (depth > 32) depth = 32;
    int64_t n = 1 + depth * 2;
    char buf[80];
    buf[0] = '\n';
    for (int64_t i = 1; i < n; i++) buf[i] = ' ';
    return she_str_from_cstr(buf, n);
}
