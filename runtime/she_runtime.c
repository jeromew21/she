#ifdef _WIN32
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
#define _POSIX_C_SOURCE 200809L
#include <arpa/inet.h>
#include <dirent.h>
#include <dlfcn.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <poll.h>
#include <pthread.h>
#include <spawn.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>
extern char **environ;
#endif

#include "she_runtime.h"

#include <errno.h>
#include <setjmp.h>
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

typedef enum GCObjectKind {
    GC_RAW = 0,
    GC_STRING = 1,
    GC_LIST = 2,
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
} GCState;

#define GC_MIN_THRESHOLD 65536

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
};

#ifdef _WIN32
static INIT_ONCE g_gc_sync_once = INIT_ONCE_STATIC_INIT;
static CRITICAL_SECTION g_gc_lock;
static CONDITION_VARIABLE g_gc_req_cv;
static CONDITION_VARIABLE g_gc_done_cv;

static BOOL CALLBACK she_gc_sync_init_cb(PINIT_ONCE once, PVOID param, PVOID *ctx) {
    (void)once; (void)param; (void)ctx;
    InitializeCriticalSection(&g_gc_lock);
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
#else
static pthread_mutex_t g_gc_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t g_gc_req_cv = PTHREAD_COND_INITIALIZER;
static pthread_cond_t g_gc_done_cv = PTHREAD_COND_INITIALIZER;

static inline void she_gc_sync_ensure(void) {}

#define she_mutex_lock(m) pthread_mutex_lock(m)
#define she_mutex_unlock(m) pthread_mutex_unlock(m)
#define she_cond_signal(c) pthread_cond_signal(c)
#define she_cond_broadcast(c) pthread_cond_broadcast(c)
#define she_cond_wait(c, m) pthread_cond_wait((c), (m))
#endif

static volatile bool g_multithreaded = false;
static volatile int g_active_threads = 1;
static volatile bool g_gc_requested = false;
static int g_safepoint_parked = 0;
static int g_blocking_threads = 0;
static uint64_t g_gc_epoch = 0;

static void *she_current_stack_bottom(void);
static void she_gc_enter_blocking(void);
static void she_gc_leave_blocking(void);

static inline void gc_lock(void) {
    if (g_multithreaded) {
        she_gc_sync_ensure();
        she_mutex_lock(&g_gc_lock);
    }
}

static inline void gc_unlock(void) {
    if (g_multithreaded) {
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
#else
#error "she fiber scheduler currently supports arm64 and x86_64"
#endif

typedef enum SheFiberState {
    FIBER_READY = 0,
    FIBER_RUNNING = 1,
    FIBER_BLOCKED = 2,
    FIBER_DONE = 3,
} SheFiberState;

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
    struct SheFiber *next_sched; /* ready, sleep, io, or waitq list */
    struct SheFiber *next_all;   /* all fibers list */
    struct SheFiber *join_head;
    struct SheFiber *join_tail;
} SheFiber;

typedef struct SheWaitQ {
    SheFiber *head;
    SheFiber *tail;
} SheWaitQ;

typedef struct SheSchedState {
    bool initialized;
    SheFiber main_fiber;
    SheFiber *current;
    SheFiber *all_head;
    SheFiber *ready_head;
    SheFiber *ready_tail;
    SheFiber *sleep_head;
    SheFiber *io_head;
    SheFiber **by_id;
    size_t by_id_cap;
    int64_t next_id;
    size_t live_count;
    void *free_stacks[SHE_FREE_STACK_POOL_MAX];
    int free_stack_count;
} SheSchedState;

static _Thread_local SheSchedState g_sched = {0};

#ifdef __APPLE__
#define SHE_ASM_SYM(name) "_" #name
#else
#define SHE_ASM_SYM(name) #name
#endif

void she_ctx_switch(SheFiberCtx *from, SheFiberCtx *to);

#if defined(__aarch64__) || defined(_M_ARM64)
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
    memset(&g_sched.main_fiber, 0, sizeof(SheFiber));
    g_sched.main_fiber.id = 0;
    g_sched.main_fiber.state = FIBER_RUNNING;
    g_sched.main_fiber.stack_top = she_current_stack_bottom();
    g_sched.current = &g_sched.main_fiber;
    g_sched.all_head = &g_sched.main_fiber;
    g_sched.next_id = 1;
    g_sched.live_count = 1;
}

static void sched_reclaim_done_stacks(void) {
    SheFiber *f = g_sched.all_head;
    while (f != NULL) {
        if (f->state == FIBER_DONE && f != g_sched.current && f->stack_base != NULL) {
            if (g_sched.free_stack_count < SHE_FREE_STACK_POOL_MAX) {
                g_sched.free_stacks[g_sched.free_stack_count++] = f->stack_base;
            } else {
                free(f->stack_base);
            }
            f->stack_base = NULL;
            f->stack_top = NULL;
        }
        f = f->next_all;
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

static SheFiber *sched_pop_ready(void) {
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
    she_pollfd_t *pfds = count <= 64 ? stack_fds : (she_pollfd_t *)malloc(count * sizeof(she_pollfd_t));
    size_t idx = 0;
    f = g_sched.io_head;
    while (f != NULL) {
        pfds[idx].fd = f->wait_fd;
        pfds[idx].events = f->wait_events;
        pfds[idx].revents = 0;
        idx++;
        f = f->next_sched;
    }
    she_gc_enter_blocking();
    int rc = she_poll(pfds, (she_nfds_t)count, timeout_ms);
    she_gc_leave_blocking();
    if (rc > 0) {
        SheFiber **prev = &g_sched.io_head;
        SheFiber *cur = g_sched.io_head;
        idx = 0;
        while (cur != NULL) {
            SheFiber *next = cur->next_sched;
            if (pfds[idx].revents != 0) {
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
                timeout_ms = diff > 0 ? (int)diff : 0;
            }
            if (g_sched.io_head != NULL) {
                sched_wake_io(timeout_ms);
            } else if (timeout_ms > 0) {
#ifdef _WIN32
                Sleep((DWORD)timeout_ms);
#else
                struct timespec ts;
                ts.tv_sec = timeout_ms / 1000;
                ts.tv_nsec = (timeout_ms % 1000) * 1000000L;
                nanosleep(&ts, NULL);
#endif
            }
            continue;
        }
        if (prev->state == FIBER_RUNNING) {
            return;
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

int64_t she_fiber_spawn(void *closure_ptr) {
    sched_init_if_needed();
    sched_reclaim_done_stacks();

    SheFiber *f = (SheFiber *)calloc(1, sizeof(SheFiber));
    int64_t id = g_sched.next_id++;
    if ((size_t)id >= g_sched.by_id_cap) {
        size_t new_cap = g_sched.by_id_cap == 0 ? 64 : g_sched.by_id_cap * 2;
        while ((size_t)id >= new_cap) {
            new_cap *= 2;
        }
        g_sched.by_id = (SheFiber **)realloc(g_sched.by_id, new_cap * sizeof(SheFiber *));
        g_sched.by_id_cap = new_cap;
    }
    g_sched.by_id[id] = f;

    void *stack_base = NULL;
    if (g_sched.free_stack_count > 0) {
        stack_base = g_sched.free_stacks[--g_sched.free_stack_count];
    } else {
        stack_base = malloc(SHE_FIBER_STACK_SIZE);
    }
    uintptr_t sp_top = ((uintptr_t)stack_base + SHE_FIBER_STACK_SIZE) & ~(uintptr_t)15;

    f->id = id;
    f->state = FIBER_READY;
    f->stack_base = stack_base;
    f->stack_top = (void *)sp_top;
    f->closure = (SheClosure *)closure_ptr;
    f->wait_fd = SHE_INVALID_SOCK;
#if defined(__aarch64__) || defined(_M_ARM64)
    f->ctx.sp = (uint64_t)sp_top;
    f->ctx.lr = (uint64_t)(uintptr_t)she_fiber_trampoline;
#else
    f->ctx.sp = (uint64_t)(sp_top - 8);
    f->ctx.rip = (uint64_t)(uintptr_t)she_fiber_trampoline;
#endif
    f->next_all = g_sched.all_head;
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

int64_t she_waitq_new(void) {
    sched_init_if_needed();
    SheWaitQ *wq = (SheWaitQ *)calloc(1, sizeof(SheWaitQ));
    return (int64_t)(intptr_t)wq;
}

void she_waitq_wait(int64_t wq_handle) {
    sched_init_if_needed();
    SheWaitQ *wq = (SheWaitQ *)(intptr_t)wq_handle;
    if (!wq) {
        return;
    }
    SheFiber *cur = g_sched.current;
    cur->state = FIBER_BLOCKED;
    cur->next_sched = NULL;
    if (wq->tail != NULL) {
        wq->tail->next_sched = cur;
    } else {
        wq->head = cur;
    }
    wq->tail = cur;
    sched_run_next();
}

void she_waitq_wake_one(int64_t wq_handle) {
    SheWaitQ *wq = (SheWaitQ *)(intptr_t)wq_handle;
    if (!wq || !wq->head) {
        return;
    }
    SheFiber *f = wq->head;
    wq->head = f->next_sched;
    if (wq->head == NULL) {
        wq->tail = NULL;
    }
    f->next_sched = NULL;
    sched_push_ready(f);
}

void she_waitq_wake_all(int64_t wq_handle) {
    SheWaitQ *wq = (SheWaitQ *)(intptr_t)wq_handle;
    if (!wq) {
        return;
    }
    SheFiber *f = wq->head;
    wq->head = NULL;
    wq->tail = NULL;
    while (f != NULL) {
        SheFiber *next = f->next_sched;
        f->next_sched = NULL;
        sched_push_ready(f);
        f = next;
    }
}

static size_t gc_hash_ptr(void *p) {
    uintptr_t x = (uintptr_t)p;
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

    g_gc.buckets = (GCTableEntry *)calloc(new_cap, sizeof(GCTableEntry));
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
    if (obj->kind == GC_LIST) {
        SheList *list = (SheList *)obj->ptr;
        if (list && list->data && list->elem_size >= (int64_t)sizeof(void *)) {
            const uint8_t *cur = list->data;
            const uint8_t *end = list->data + (size_t)list->count * (size_t)list->elem_size;
            while (cur + sizeof(void *) <= end) {
                void *candidate = NULL;
                memcpy(&candidate, cur, sizeof(void *));
                gc_mark_ptr(candidate);
                cur += sizeof(void *);
            }
        }
        return;
    }
    const uint8_t *cur = (const uint8_t *)obj->ptr;
    const uint8_t *end = cur + obj->size;
    while (cur + sizeof(void *) <= end) {
        void *candidate = NULL;
        memcpy(&candidate, cur, sizeof(void *));
        gc_mark_ptr(candidate);
        cur += sizeof(void *);
    }
}

static void gc_mark_ptr(void *p) {
    uintptr_t up = (uintptr_t)p;
    if (up < g_gc.min_ptr || up > g_gc.max_ptr || (up & (sizeof(void *) - 1)) != 0) {
        return;
    }
    GCObject *obj = gc_table_find(p);
    if (obj != NULL) {
        gc_mark_object(obj);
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
    if (obj->kind == GC_STRING) {
        free(obj->ptr);
    } else if (obj->kind == GC_LIST) {
        SheList *l = (SheList *)obj->ptr;
        if (l) {
            free(l->data);
            free(l);
        }
    } else {
        free(obj->ptr);
    }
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
            GCSlab *slab = (GCSlab *)malloc(sizeof(GCSlab));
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
    g_gc.count++;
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
    struct SheThreadArg *next;
} SheThreadArg;

static SheThreadArg *g_thread_args = NULL;

typedef struct SheThreadRecord {
    void *stack_bottom;
    volatile uintptr_t stack_top;
    jmp_buf regs;
    bool in_blocking;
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
    if (!g_multithreaded || t_thread_rec == NULL) {
        return;
    }
    she_gc_sync_ensure();
    she_mutex_lock(&g_gc_lock);
    while (g_gc_requested) {
        gc_safepoint_locked();
    }
    volatile uintptr_t sp_marker = 0;
    setjmp(t_thread_rec->regs);
    t_thread_rec->stack_top = (uintptr_t)(const void *)&sp_marker;
    t_thread_rec->in_blocking = true;
    g_blocking_threads++;
    she_cond_signal(&g_gc_req_cv);
    she_mutex_unlock(&g_gc_lock);
}

static void she_gc_leave_blocking(void) {
    if (!g_multithreaded || t_thread_rec == NULL) {
        return;
    }
    she_gc_sync_ensure();
    she_mutex_lock(&g_gc_lock);
    while (g_gc_requested) {
        she_cond_wait(&g_gc_done_cv, &g_gc_lock);
    }
    t_thread_rec->in_blocking = false;
    g_blocking_threads--;
    she_mutex_unlock(&g_gc_lock);
}

#if defined(__clang__) || defined(__GNUC__)
__attribute__((noinline))
#endif
static void she_gc_collect_locked(void) {
    if (g_gc.collecting) {
        return;
    }
    g_gc.collecting = true;
    g_gc.marked_count = 0;

    jmp_buf regs;
    setjmp(regs);
    gc_scan_stack_range((uintptr_t)(const void *)&regs,
                        (uintptr_t)(const void *)&regs + sizeof(regs));

    volatile uintptr_t stack_top_marker = 0;
    uintptr_t self_sp = (uintptr_t)(const void *)&stack_top_marker;

    if (g_multithreaded && g_threads != NULL) {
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

    size_t dead_count = g_gc.count > g_gc.marked_count ? g_gc.count - g_gc.marked_count : 0;
    bool rebuild_table = (dead_count > g_gc.marked_count) && (g_gc.bucket_cap > 0);
    GCObject **prev = &g_gc.head;
    GCObject *cur = g_gc.head;
    while (cur != NULL) {
        if (cur->marked) {
            cur->marked = false;
            prev = &cur->next;
            cur = cur->next;
        } else {
            GCObject *unreached = cur;
            cur = cur->next;
            *prev = cur;
            if (!rebuild_table) {
                gc_table_erase(unreached->ptr);
            }
            if (g_gc.count > 0) {
                g_gc.count--;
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

    size_t next_thresh = g_gc.count * 2 + g_gc.count / 2;
    g_gc.next_gc = next_thresh > GC_MIN_THRESHOLD ? next_thresh : GC_MIN_THRESHOLD;
    g_gc.collecting = false;
}

static void gc_maybe_collect(void) {
    if (!g_multithreaded) {
        if (!g_gc.collecting && g_gc.stack_bottom != NULL && g_gc.count >= g_gc.next_gc) {
            she_gc_collect_locked();
        }
        return;
    }
    if (g_gc_requested) {
        she_gc_sync_ensure();
        she_mutex_lock(&g_gc_lock);
        gc_safepoint_locked();
        she_mutex_unlock(&g_gc_lock);
        return;
    }
    if (!g_gc.collecting && g_gc.stack_bottom != NULL && g_gc.count >= g_gc.next_gc) {
        she_gc_sync_ensure();
        she_mutex_lock(&g_gc_lock);
        while (g_gc_requested || g_safepoint_parked > 0) {
            if (g_gc_requested) {
                gc_safepoint_locked();
            } else {
                she_cond_wait(&g_gc_done_cv, &g_gc_lock);
            }
        }
        if (!g_gc.collecting && g_gc.count >= g_gc.next_gc) {
            g_gc_requested = true;
            while ((g_safepoint_parked + g_blocking_threads) < g_active_threads - 1) {
                she_cond_wait(&g_gc_req_cv, &g_gc_lock);
            }
            she_gc_collect_locked();
            g_gc_epoch++;
            g_gc_requested = false;
            she_cond_broadcast(&g_gc_done_cv);
        }
        she_mutex_unlock(&g_gc_lock);
    }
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
    if (g_ascii_inited) {
        return;
    }
    gc_lock();
    if (!g_ascii_inited) {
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
        g_ascii_inited = 1;
    }
    gc_unlock();
}

void she_gc_init(void *stack_bottom) {
    she_init_static_strings();
    g_gc.stack_bottom = stack_bottom;
    if (t_thread_rec == NULL) {
        SheThreadRecord *rec = (SheThreadRecord *)calloc(1, sizeof(SheThreadRecord));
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
    if (g_gc.global_count >= g_gc.global_cap) {
        size_t new_cap = g_gc.global_cap == 0 ? 64 : g_gc.global_cap * 2;
        g_gc.global_roots = (void **)realloc(g_gc.global_roots, new_cap * sizeof(void *));
        g_gc.global_cap = new_cap;
    }
    g_gc.global_roots[g_gc.global_count++] = global_slot_addr;
}

#if defined(__clang__) || defined(__GNUC__)
__attribute__((noinline))
#endif
void she_gc_collect(void) {
    if (!g_multithreaded) {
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
    while ((g_safepoint_parked + g_blocking_threads) < g_active_threads - 1) {
        she_cond_wait(&g_gc_req_cv, &g_gc_lock);
    }
    she_gc_collect_locked();
    g_gc_epoch++;
    g_gc_requested = false;
    she_cond_broadcast(&g_gc_done_cv);
    she_mutex_unlock(&g_gc_lock);
}

int64_t she_gc_count(void) {
    return (int64_t)g_gc.count;
}

void she_gc_shutdown(void) {
    GCObject *cur = g_gc.head;
    while (cur != NULL) {
        GCObject *next = cur->next;
        if (cur->kind == GC_STRING) {
            free(cur->ptr);
        } else if (cur->kind == GC_LIST) {
            SheList *l = (SheList *)cur->ptr;
            if (l) {
                free(l->data);
                free(l);
            }
        } else {
            free(cur->ptr);
        }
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
    free(g_gc.global_roots);
    g_gc.global_roots = NULL;
    g_gc.global_count = 0;
    g_gc.global_cap = 0;
    g_gc.stack_bottom = NULL;
    g_gc.count = 0;
    g_gc.next_gc = GC_MIN_THRESHOLD;
}

void *she_alloc(int64_t size) {
    if (size <= 0) {
        size = 1;
    }
    void *mem = calloc(1, (size_t)size);
    if (!mem) {
        fprintf(stderr, "Runtime error: out of memory in she_alloc\n");
        exit(1);
    }
    gc_maybe_collect();
    return gc_register(mem, (size_t)size, GC_RAW);
}

SheString *she_str_from_cstr(const char *s, int64_t len) {
    if (len <= 0) {
        return &g_empty_str;
    }
    if (len == 1 && s != NULL) {
        if (!g_ascii_inited) {
            she_init_static_strings();
        }
        return &g_ascii_chars[(uint8_t)s[0]];
    }
    if ((uint64_t)len > SIZE_MAX - sizeof(SheString) - 1) {
        fprintf(stderr, "Runtime error: string length overflow\n");
        exit(1);
    }
    SheString *str = (SheString *)malloc(sizeof(SheString) + (size_t)len + 1);
    if (!str) {
        fprintf(stderr, "Runtime error: out of memory in she_str_from_cstr\n");
        exit(1);
    }
    str->length = len;
    str->data = (char *)(str + 1);
    if (s != NULL) {
        memcpy(str->data, s, (size_t)len);
    }
    str->data[len] = '\0';
    gc_maybe_collect();
    return (SheString *)gc_register(str, sizeof(SheString), GC_STRING);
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
    SheString *str = (SheString *)malloc(sizeof(SheString) + (size_t)total + 1);
    if (!str) {
        fprintf(stderr, "Runtime error: out of memory in she_str_concat\n");
        exit(1);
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
    gc_maybe_collect();
    return (SheString *)gc_register(str, sizeof(SheString), GC_STRING);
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

int64_t she_str_len(const SheString *s) {
    return s ? s->length : 0;
}

SheString *she_str_at(const SheString *s, int64_t idx) {
    if (!s || idx < 0 || idx >= s->length) {
        return &g_empty_str;
    }
    if (!g_ascii_inited) {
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
    return she_str_from_cstr(s->data + lo, hi - lo);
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
    SheString *res = (SheString *)malloc(sizeof(SheString) + (size_t)total + 1);
    if (!res) {
        fprintf(stderr, "Runtime error: out of memory in she_str_join\n");
        exit(1);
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
    gc_register(res, sizeof(SheString) + (size_t)total + 1, GC_STRING);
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
    if (!g_ascii_inited) {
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

const char *she_str_from_int(int64_t n) {
    return she_int_to_str(n)->data;
}

SheString *she_double_to_str(double v) {
    char buf[64];
    int n = snprintf(buf, sizeof(buf), "%g", v);
    return she_str_from_cstr(buf, n);
}

SheString *she_bool_to_str(int8_t v) {
    return v ? she_str_from_cstr("true", 4) : she_str_from_cstr("false", 5);
}

SheString *she_json_quote_str(SheString *s) {
    if (!s || s->length <= 0) return she_str_from_cstr("\"\"", 2);
    if ((uint64_t)s->length > (SIZE_MAX - 8) / 2) {
        fprintf(stderr, "Runtime error: string length overflow in she_json_quote_str\n");
        exit(1);
    }
    size_t cap = (size_t)s->length * 2 + 4;
    char *buf = (char *)malloc(cap);
    if (!buf) {
        fprintf(stderr, "Runtime error: out of memory in she_json_quote_str\n");
        exit(1);
    }
    size_t out = 0;
    buf[out++] = '"';
    for (int64_t i = 0; i < s->length; i++) {
        unsigned char c = (unsigned char)s->data[i];
        if (out + 8 >= cap) {
            if (cap > SIZE_MAX / 2) {
                free(buf);
                fprintf(stderr, "Runtime error: buffer overflow in she_json_quote_str\n");
                exit(1);
            }
            cap *= 2;
            char *nb = (char *)realloc(buf, cap);
            if (!nb) {
                free(buf);
                fprintf(stderr, "Runtime error: out of memory in she_json_quote_str\n");
                exit(1);
            }
            buf = nb;
        }
        if (c == '"') { buf[out++] = '\\'; buf[out++] = '"'; }
        else if (c == '\\') { buf[out++] = '\\'; buf[out++] = '\\'; }
        else if (c == '\n') { buf[out++] = '\\'; buf[out++] = 'n'; }
        else if (c == '\r') { buf[out++] = '\\'; buf[out++] = 'r'; }
        else if (c == '\t') { buf[out++] = '\\'; buf[out++] = 't'; }
        else if (c < 0x20) {
            out += (size_t)snprintf(buf + out, 8, "\\u%04x", (unsigned int)c);
        } else {
            buf[out++] = (char)c;
        }
    }
    buf[out++] = '"';
    SheString *res = she_str_from_cstr(buf, (int64_t)out);
    free(buf);
    return res;
}

SheList *she_list_new(int64_t elem_size, int64_t initial_count) {
    if (elem_size <= 0) {
        elem_size = 8;
    }
    if (initial_count < 0) {
        initial_count = 0;
    }
    SheList *list = (SheList *)malloc(sizeof(SheList));
    if (!list) {
        fprintf(stderr, "Runtime error: out of memory in she_list_new\n");
        exit(1);
    }
    list->count = initial_count;
    list->capacity = initial_count;
    list->elem_size = elem_size;
    if (initial_count == 0) {
        list->data = NULL;
    } else {
        if ((uint64_t)initial_count > SIZE_MAX / (size_t)elem_size) {
            free(list);
            fprintf(stderr, "Runtime error: list size overflow in she_list_new\n");
            exit(1);
        }
        list->data = (uint8_t *)calloc((size_t)initial_count, (size_t)elem_size);
        if (!list->data) {
            free(list);
            fprintf(stderr, "Runtime error: out of memory in she_list_new\n");
            exit(1);
        }
    }
    gc_maybe_collect();
    return (SheList *)gc_register(list, sizeof(SheList), GC_LIST);
}

void she_list_append(SheList *list, const void *elem_ptr) {
    if (!list) {
        return;
    }
    if (list->count >= list->capacity) {
        int64_t new_cap = list->capacity == 0 ? 8 : list->capacity * 2;
        if (list->capacity > INT64_MAX / 2 ||
            (list->elem_size > 0 && (uint64_t)new_cap > SIZE_MAX / (size_t)list->elem_size)) {
            fprintf(stderr, "Runtime error: list capacity overflow\n");
            exit(1);
        }
        uint8_t *new_data = (uint8_t *)realloc(list->data, (size_t)new_cap * (size_t)list->elem_size);
        if (!new_data) {
            fprintf(stderr, "Runtime error: out of memory in she_list_append\n");
            exit(1);
        }
        list->capacity = new_cap;
        list->data = new_data;
    }
    if (list->elem_size == 8) {
        uint64_t v;
        memcpy(&v, elem_ptr, 8);
        ((uint64_t *)list->data)[list->count] = v;
    } else {
        memcpy(list->data + list->count * list->elem_size, elem_ptr, (size_t)list->elem_size);
    }
    list->count++;
}

static void runtime_abort(int64_t line, const char *msg) {
    fprintf(stderr, "Runtime error (line %lld): %s\n", (long long)line, msg);
    exit(1);
}

void she_list_get(const SheList *list, int64_t idx, void *out_ptr, int64_t line) {
    if (!list || idx < 0 || idx >= list->count) {
        char buf[128];
        snprintf(buf, sizeof(buf), "List index %lld out of bounds (length %lld)",
                 (long long)idx, (long long)(list ? list->count : 0));
        runtime_abort(line, buf);
    }
    if (list->elem_size == 8) {
        uint64_t v = ((const uint64_t *)list->data)[idx];
        memcpy(out_ptr, &v, 8);
    } else {
        memcpy(out_ptr, list->data + idx * list->elem_size, (size_t)list->elem_size);
    }
}

void she_list_set(SheList *list, int64_t idx, const void *in_ptr, int64_t line) {
    if (!list || idx < 0 || idx >= list->count) {
        char buf[128];
        snprintf(buf, sizeof(buf), "List index %lld out of bounds (length %lld)",
                 (long long)idx, (long long)(list ? list->count : 0));
        runtime_abort(line, buf);
    }
    if (list->elem_size == 8) {
        uint64_t v;
        memcpy(&v, in_ptr, 8);
        ((uint64_t *)list->data)[idx] = v;
    } else {
        memcpy(list->data + idx * list->elem_size, in_ptr, (size_t)list->elem_size);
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
}

int64_t she_list_len(const SheList *list) {
    return list ? list->count : 0;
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

int64_t she_slice_len(const SheSlice *s) {
    return s ? s->len : 0;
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
    while ((c = fgetc(stdin)) != EOF) {
        if (len + 1 >= cap) {
            cap *= 2;
            char *nb = (char *)realloc(line, cap);
            if (!nb) {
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

SheString *she_fs_read_file(const SheString *path) {
    if (!path || !path->data) {
        return NULL;
    }
    FILE *f = fopen(path->data, "rb");
    if (!f) {
        return NULL;
    }
    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f);
        return NULL;
    }
    long sz = ftell(f);
    if (sz < 0) {
        fclose(f);
        return NULL;
    }
    rewind(f);
    char *buf = (char *)malloc((size_t)sz + 1);
    if (!buf) {
        fclose(f);
        return NULL;
    }
    size_t got = sz > 0 ? fread(buf, 1, (size_t)sz, f) : 0;
    fclose(f);
    SheString *res = she_str_from_cstr(buf, (int64_t)got);
    free(buf);
    return res;
}

int8_t she_fs_write_file(const SheString *path, const SheString *content) {
    if (!path || !path->data) {
        return 0;
    }
    FILE *f = fopen(path->data, "wb");
    if (!f) {
        return 0;
    }
    int8_t ok = 1;
    if (content && content->data && content->length > 0) {
        size_t wrote = fwrite(content->data, 1, (size_t)content->length, f);
        if (wrote != (size_t)content->length) {
            ok = 0;
        }
    }
    if (fclose(f) != 0) {
        ok = 0;
    }
    return ok;
}

SheList *she_fs_read_bytes(const SheString *path) {
    if (!path || !path->data) {
        return NULL;
    }
    FILE *f = fopen(path->data, "rb");
    if (!f) {
        return NULL;
    }
    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f);
        return NULL;
    }
    long sz = ftell(f);
    if (sz < 0) {
        fclose(f);
        return NULL;
    }
    rewind(f);
    uint8_t *buf = (uint8_t *)malloc((size_t)sz + 1);
    if (!buf) {
        fclose(f);
        return NULL;
    }
    size_t got = sz > 0 ? fread(buf, 1, (size_t)sz, f) : 0;
    fclose(f);
    SheList *list = she_list_new((int64_t)sizeof(int64_t), (int64_t)got);
    int64_t *dst = (int64_t *)list->data;
    for (size_t i = 0; i < got; ++i) {
        dst[i] = (int64_t)buf[i];
    }
    free(buf);
    return list;
}

int8_t she_fs_write_bytes(const SheString *path, const SheList *bytes) {
    if (!path || !path->data) {
        return 0;
    }
    FILE *f = fopen(path->data, "wb");
    if (!f) {
        return 0;
    }
    int8_t ok = 1;
    if (bytes && bytes->count > 0) {
        size_t n = (size_t)bytes->count;
        uint8_t *buf = (uint8_t *)malloc(n);
        const int64_t *vals = (const int64_t *)bytes->data;
        for (size_t i = 0; i < n; ++i) {
            buf[i] = (uint8_t)(vals[i] & 0xFF);
        }
        if (fwrite(buf, 1, n, f) != n) {
            ok = 0;
        }
        free(buf);
    }
    if (fclose(f) != 0) {
        ok = 0;
    }
    return ok;
}

int64_t she_double_to_bits(double v) {
    int64_t bits = 0;
    memcpy(&bits, &v, sizeof(int64_t));
    return bits;
}

double she_bits_to_double(int64_t bits) {
    double v = 0.0;
    memcpy(&v, &bits, sizeof(double));
    return v;
}

static void she_bin_push_u8(SheList *bytes, uint8_t b) {
    int64_t v = (int64_t)b;
    she_list_append(bytes, &v);
}

static uint8_t she_bin_pop_u8(const SheList *bytes, int64_t *pos) {
    if (!bytes || !pos || *pos < 0 || *pos >= bytes->count) {
        return 0;
    }
    const int64_t *vals = (const int64_t *)bytes->data;
    uint8_t b = (uint8_t)(vals[*pos] & 0xFF);
    (*pos)++;
    return b;
}

void she_bin_write_i64(SheList *bytes, int64_t v) {
    uint64_t zz = ((uint64_t)v << 1) ^ (uint64_t)(v >> 63);
    for (int shift = 56; shift >= 0; shift -= 8) {
        she_bin_push_u8(bytes, (uint8_t)((zz >> shift) & 0xFF));
    }
}

int64_t she_bin_read_i64(const SheList *bytes, int64_t *pos) {
    uint64_t zz = 0;
    for (int i = 0; i < 8; ++i) {
        zz = (zz << 8) | (uint64_t)she_bin_pop_u8(bytes, pos);
    }
    return (int64_t)((zz >> 1) ^ -(int64_t)(zz & 1));
}

int64_t she_bin_read_count(const SheList *bytes, int64_t *pos) {
    int64_t n = she_bin_read_i64(bytes, pos);
    if (n <= 0 || !bytes || !pos || *pos < 0 || *pos >= bytes->count) {
        return 0;
    }
    int64_t rem = bytes->count - *pos;
    if (n > rem) {
        return rem;
    }
    return n;
}

void she_bin_write_double(SheList *bytes, double v) {
    int64_t bits = she_double_to_bits(v);
    she_bin_write_i64(bytes, bits);
}

double she_bin_read_double(const SheList *bytes, int64_t *pos) {
    int64_t bits = she_bin_read_i64(bytes, pos);
    return she_bits_to_double(bits);
}

void she_bin_write_bool(SheList *bytes, int8_t v) {
    she_bin_push_u8(bytes, v ? 1 : 0);
}

int8_t she_bin_read_bool(const SheList *bytes, int64_t *pos) {
    return she_bin_pop_u8(bytes, pos) != 0 ? 1 : 0;
}

void she_bin_write_str(SheList *bytes, const SheString *s) {
    int64_t n = (s && s->data) ? s->length : 0;
    she_bin_write_i64(bytes, n);
    for (int64_t i = 0; i < n; ++i) {
        she_bin_push_u8(bytes, (uint8_t)s->data[i]);
    }
}

SheString *she_bin_read_str(const SheList *bytes, int64_t *pos) {
    int64_t n = she_bin_read_i64(bytes, pos);
    if (n <= 0 || !bytes || !pos || *pos < 0 || *pos >= bytes->count) {
        return she_str_from_cstr("", 0);
    }
    int64_t rem = bytes->count - *pos;
    if (n > rem) {
        n = rem;
    }
    char *buf = (char *)malloc((size_t)n + 1);
    if (!buf) {
        return she_str_from_cstr("", 0);
    }
    for (int64_t i = 0; i < n; ++i) {
        buf[i] = (char)she_bin_pop_u8(bytes, pos);
    }
    buf[n] = '\0';
    SheString *res = she_str_from_cstr(buf, n);
    free(buf);
    return res;
}

int8_t she_fs_exists(const SheString *path) {
    if (!path || !path->data) {
        return 0;
    }
    she_stat_t st;
    return she_stat_fn(path->data, &st) == 0 ? 1 : 0;
}

int64_t she_fs_mtime(const SheString *path) {
    if (!path || !path->data) {
        return -1;
    }
    she_stat_t st;
    if (she_stat_fn(path->data, &st) != 0) {
        return -1;
    }
    return (int64_t)st.st_mtime;
}

int64_t she_fs_append_file(const char *path, const char *content) {
    if (!path || !content) {
        return 0;
    }
    FILE *f = fopen(path, "ab");
    if (!f) {
        return 0;
    }
    size_t len = strlen(content);
    int64_t ok = 1;
    if (len > 0 && fwrite(content, 1, len, f) != len) {
        ok = 0;
    }
    if (fclose(f) != 0) {
        ok = 0;
    }
    return ok;
}

int64_t she_fs_file_size(const char *path) {
    if (!path) {
        return -1;
    }
    she_stat_t st;
    if (she_stat_fn(path, &st) != 0) {
        return -1;
    }
    return (int64_t)st.st_size;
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
        cur->sleep_until_ms = sched_now_ms() + ms;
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
static inline void net_init_once(void) {}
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
    she_gc_enter_blocking();
    she_poll(&pfd, 1, -1);
    she_gc_leave_blocking();
}

int64_t she_net_listen(const SheString *host, int64_t port) {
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
    if (!host || !host->data || host->length <= 0) {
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
    if (getaddrinfo(host->data, port_buf, &hints, &res) != 0 || !res) {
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

SheString *she_net_read(int64_t fd, int64_t max_bytes) {
    if (max_bytes <= 0) {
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
    if (fd >= 0) {
        she_closesocket((she_sock_t)fd);
    }
}

/* --- Dynamic TLS (OpenSSL / LibreSSL via dlopen / LoadLibrary) --- */
typedef struct {
    void *lib;
    int tried;
    int ok;
    const void *(*TLS_client_method)(void);
    void *(*SSL_CTX_new)(const void *);
    void (*SSL_CTX_free)(void *);
    int (*SSL_CTX_set_default_verify_paths)(void *);
    void (*SSL_CTX_set_verify)(void *, int, void *);
    void *(*SSL_new)(void *);
    int (*SSL_set_fd)(void *, int);
    long (*SSL_ctrl)(void *, int, long, void *);
    int (*SSL_set1_host)(void *, const char *);
    int (*SSL_connect)(void *);
    int (*SSL_read)(void *, void *, int);
    int (*SSL_write)(void *, const void *, int);
    int (*SSL_shutdown)(void *);
    void (*SSL_free)(void *);
    int (*SSL_get_error)(const void *, int);
} SheSslApi;

static SheSslApi g_ssl_api;

#define SHE_MAX_TLS_CONNS 256
typedef struct {
    int in_use;
    void *ssl;
    void *ctx;
    int64_t fd;
} SheTlsSlot;

static SheTlsSlot g_tls_slots[SHE_MAX_TLS_CONNS];

static int she_ssl_ensure_loaded(void) {
    if (g_ssl_api.tried) {
        return g_ssl_api.ok;
    }
    g_ssl_api.tried = 1;
#ifdef _WIN32
    const char *cands[] = { "libssl-3-x64.dll", "libssl-1_1-x64.dll", "libssl.dll", NULL };
    HMODULE lib = NULL;
    for (int i = 0; cands[i]; i++) {
        lib = LoadLibraryA(cands[i]);
        if (lib) break;
    }
    if (!lib) return 0;
    #define SHE_SSL_SYM(nm) *(void **)(&g_ssl_api.nm) = (void *)GetProcAddress(lib, #nm)
#else
    const char *cands[] = {
        "/opt/homebrew/opt/openssl@4/lib/libssl.dylib",
        "/opt/homebrew/opt/openssl@3/lib/libssl.dylib",
        "/opt/homebrew/opt/openssl@1.1/lib/libssl.dylib",
        "/usr/local/opt/openssl@3/lib/libssl.dylib",
        "/usr/local/opt/openssl@1.1/lib/libssl.dylib",
        "libssl.4.dylib", "libssl.3.dylib",
        "libssl.so.3", "libssl.so.1.1", "libssl.so",
        "libssl.dylib", NULL
    };
    void *lib = NULL;
    for (int i = 0; cands[i]; i++) {
        lib = dlopen(cands[i], RTLD_LAZY | RTLD_LOCAL);
        if (lib) break;
    }
    if (!lib) return 0;
    #define SHE_SSL_SYM(nm) *(void **)(&g_ssl_api.nm) = dlsym(lib, #nm)
#endif
    g_ssl_api.lib = (void *)lib;
    SHE_SSL_SYM(TLS_client_method);
    if (!g_ssl_api.TLS_client_method) {
        *(void **)(&g_ssl_api.TLS_client_method) =
#ifdef _WIN32
            (void *)GetProcAddress(lib, "SSLv23_client_method");
#else
            dlsym(lib, "SSLv23_client_method");
#endif
    }
    SHE_SSL_SYM(SSL_CTX_new);
    SHE_SSL_SYM(SSL_CTX_free);
    SHE_SSL_SYM(SSL_CTX_set_default_verify_paths);
    SHE_SSL_SYM(SSL_CTX_set_verify);
    SHE_SSL_SYM(SSL_new);
    SHE_SSL_SYM(SSL_set_fd);
    SHE_SSL_SYM(SSL_ctrl);
    SHE_SSL_SYM(SSL_set1_host);
    SHE_SSL_SYM(SSL_connect);
    SHE_SSL_SYM(SSL_read);
    SHE_SSL_SYM(SSL_write);
    SHE_SSL_SYM(SSL_shutdown);
    SHE_SSL_SYM(SSL_free);
    SHE_SSL_SYM(SSL_get_error);
    #undef SHE_SSL_SYM
    if (!g_ssl_api.TLS_client_method || !g_ssl_api.SSL_CTX_new || !g_ssl_api.SSL_new ||
        !g_ssl_api.SSL_set_fd || !g_ssl_api.SSL_connect || !g_ssl_api.SSL_read ||
        !g_ssl_api.SSL_write || !g_ssl_api.SSL_free || !g_ssl_api.SSL_CTX_free ||
        !g_ssl_api.SSL_get_error) {
        return 0;
    }
    g_ssl_api.ok = 1;
    return 1;
}

int64_t she_tls_connect(const SheString *host, int64_t port) {
    gc_lock();
    int ssl_ok = she_ssl_ensure_loaded();
    gc_unlock();
    if (!ssl_ok || !host || !host->data) {
        return -1;
    }
    int64_t fd = she_net_connect(host, port);
    if (fd < 0) {
        return -1;
    }
    const void *meth = g_ssl_api.TLS_client_method();
    void *ctx = meth ? g_ssl_api.SSL_CTX_new(meth) : NULL;
    if (!ctx) {
        she_net_close(fd);
        return -1;
    }
    if (!g_ssl_api.SSL_CTX_set_default_verify_paths ||
        g_ssl_api.SSL_CTX_set_default_verify_paths(ctx) != 1 ||
        !g_ssl_api.SSL_CTX_set_verify ||
        !g_ssl_api.SSL_set1_host) {
        g_ssl_api.SSL_CTX_free(ctx);
        she_net_close(fd);
        return -1;
    }
    g_ssl_api.SSL_CTX_set_verify(ctx, 1 /* SSL_VERIFY_PEER */, NULL);
    void *ssl = g_ssl_api.SSL_new(ctx);
    if (!ssl) {
        g_ssl_api.SSL_CTX_free(ctx);
        she_net_close(fd);
        return -1;
    }
    g_ssl_api.SSL_set_fd(ssl, (int)fd);
    if (g_ssl_api.SSL_ctrl) {
        g_ssl_api.SSL_ctrl(ssl, 55 /* SSL_CTRL_SET_TLSEXT_HOSTNAME */, 0, (void *)host->data);
    }
    if (g_ssl_api.SSL_set1_host(ssl, host->data) != 1) {
        g_ssl_api.SSL_free(ssl);
        g_ssl_api.SSL_CTX_free(ctx);
        she_net_close(fd);
        return -1;
    }
    for (;;) {
        int rc = g_ssl_api.SSL_connect(ssl);
        if (rc == 1) {
            break;
        }
        int err = g_ssl_api.SSL_get_error(ssl, rc);
        if (err == 2 /* SSL_ERROR_WANT_READ */) {
            net_wait_fd((she_sock_t)fd, POLLIN);
            continue;
        }
        if (err == 3 /* SSL_ERROR_WANT_WRITE */) {
            net_wait_fd((she_sock_t)fd, POLLOUT);
            continue;
        }
        g_ssl_api.SSL_free(ssl);
        g_ssl_api.SSL_CTX_free(ctx);
        she_net_close(fd);
        return -1;
    }
    gc_lock();
    for (int i = 1; i < SHE_MAX_TLS_CONNS; i++) {
        if (!g_tls_slots[i].in_use) {
            g_tls_slots[i].in_use = 1;
            g_tls_slots[i].ssl = ssl;
            g_tls_slots[i].ctx = ctx;
            g_tls_slots[i].fd = fd;
            gc_unlock();
            return (int64_t)i;
        }
    }
    gc_unlock();
    g_ssl_api.SSL_free(ssl);
    g_ssl_api.SSL_CTX_free(ctx);
    she_net_close(fd);
    return -1;
}

SheString *she_tls_read(int64_t handle, int64_t max_bytes) {
    if (handle <= 0 || handle >= SHE_MAX_TLS_CONNS || !g_tls_slots[handle].in_use || max_bytes <= 0) {
        return she_str_from_cstr("", 0);
    }
    if (max_bytes > 67108864) {
        max_bytes = 67108864;
    }
    char *buf = (char *)malloc((size_t)max_bytes);
    if (!buf) {
        return she_str_from_cstr("", 0);
    }
    void *ssl = g_tls_slots[handle].ssl;
    int64_t fd = g_tls_slots[handle].fd;
    for (;;) {
        int n = g_ssl_api.SSL_read(ssl, buf, (int)max_bytes);
        if (n > 0) {
            SheString *s = she_str_from_cstr(buf, (int64_t)n);
            free(buf);
            return s;
        }
        int err = g_ssl_api.SSL_get_error(ssl, n);
        if (err == 2 /* SSL_ERROR_WANT_READ */) {
            net_wait_fd((she_sock_t)fd, POLLIN);
            continue;
        }
        if (err == 3 /* SSL_ERROR_WANT_WRITE */) {
            net_wait_fd((she_sock_t)fd, POLLOUT);
            continue;
        }
        free(buf);
        return she_str_from_cstr("", 0);
    }
}

int64_t she_tls_write(int64_t handle, const SheString *data) {
    if (handle <= 0 || handle >= SHE_MAX_TLS_CONNS || !g_tls_slots[handle].in_use) {
        return -1;
    }
    if (!data || !data->data || data->length <= 0) {
        return 0;
    }
    void *ssl = g_tls_slots[handle].ssl;
    int64_t fd = g_tls_slots[handle].fd;
    int64_t total = 0;
    while (total < data->length) {
        int n = g_ssl_api.SSL_write(ssl, data->data + total, (int)(data->length - total));
        if (n > 0) {
            total += (int64_t)n;
            continue;
        }
        int err = g_ssl_api.SSL_get_error(ssl, n);
        if (err == 2 /* SSL_ERROR_WANT_READ */) {
            net_wait_fd((she_sock_t)fd, POLLIN);
            continue;
        }
        if (err == 3 /* SSL_ERROR_WANT_WRITE */) {
            net_wait_fd((she_sock_t)fd, POLLOUT);
            continue;
        }
        return -1;
    }
    return total;
}

void she_tls_close(int64_t handle) {
    gc_lock();
    if (handle <= 0 || handle >= SHE_MAX_TLS_CONNS || !g_tls_slots[handle].in_use) {
        gc_unlock();
        return;
    }
    void *ssl = g_tls_slots[handle].ssl;
    void *ctx = g_tls_slots[handle].ctx;
    int64_t fd = g_tls_slots[handle].fd;
    g_tls_slots[handle].in_use = 0;
    g_tls_slots[handle].ssl = NULL;
    g_tls_slots[handle].ctx = NULL;
    g_tls_slots[handle].fd = -1;
    gc_unlock();
    if (g_ssl_api.SSL_shutdown) {
        g_ssl_api.SSL_shutdown(ssl);
    }
    g_ssl_api.SSL_free(ssl);
    g_ssl_api.SSL_CTX_free(ctx);
    she_net_close(fd);
}

int64_t she_udp_bind(const SheString *host, int64_t port) {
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
    if (fd < 0 || !host || !host->data || !data || !data->data) {
        return -1;
    }
    struct addrinfo hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_DGRAM;
    char port_buf[16];
    snprintf(port_buf, sizeof(port_buf), "%lld", (long long)port);
    struct addrinfo *res = NULL;
    if (getaddrinfo(host->data, port_buf, &hints, &res) != 0 || !res) {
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
    if (fd < 0 || max_bytes <= 0) {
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

typedef struct FmtBuf {
    char *data;
    size_t len;
    size_t cap;
} FmtBuf;

static void fmt_buf_append(FmtBuf *b, const char *s, size_t n) {
    if (n == 0) {
        return;
    }
    if (b->len + n + 1 > b->cap) {
        size_t new_cap = b->cap == 0 ? 256 : b->cap * 2;
        while (b->len + n + 1 > new_cap) {
            new_cap *= 2;
        }
        b->data = (char *)realloc(b->data, new_cap);
        b->cap = new_cap;
    }
    memcpy(b->data + b->len, s, n);
    b->len += n;
}

static void fmt_buf_append_ch(FmtBuf *b, char c) {
    fmt_buf_append(b, &c, 1);
}

static void fmt_append_arg_default(FmtBuf *b, const SheFmtArg *a) {
    char tmp[64];
    if (a->kind == 0) {
        int n = snprintf(tmp, sizeof(tmp), "%lld", (long long)a->i_val);
        if (n > 0) fmt_buf_append(b, tmp, (size_t)n);
    } else if (a->kind == 1) {
        int n = snprintf(tmp, sizeof(tmp), "%g", a->d_val);
        if (n > 0) fmt_buf_append(b, tmp, (size_t)n);
    } else if (a->kind == 2) {
        const char *bs = a->i_val ? "true" : "false";
        fmt_buf_append(b, bs, strlen(bs));
    } else if (a->kind == 4) {
        char cbuf[4];
        size_t cn = she_utf8_encode((int32_t)a->i_val, cbuf);
        fmt_buf_append(b, cbuf, cn);
    } else if (a->kind == 3) {
        const SheString *s = (const SheString *)a->p_val;
        if (s && s->data && s->length > 0) {
            fmt_buf_append(b, s->data, (size_t)s->length);
        }
    }
}

SheString *she_sprintf(const SheString *fmt, int64_t argc, const SheFmtArg *argv) {
    if (!fmt || !fmt->data) {
        return she_str_from_cstr("", 0);
    }
    FmtBuf b = {0};
    int64_t arg_idx = 0;
    int64_t i = 0;
    int64_t n = fmt->length;
    const char *f = fmt->data;

    while (i < n) {
        if (f[i] == '\\' && i + 1 < n) {
            char nxt = f[i + 1];
            if (nxt == 'n') {
                fmt_buf_append_ch(&b, '\n');
                i += 2;
                continue;
            } else if (nxt == 't') {
                fmt_buf_append_ch(&b, '\t');
                i += 2;
                continue;
            } else if (nxt == 'r') {
                fmt_buf_append_ch(&b, '\r');
                i += 2;
                continue;
            } else if (nxt == '\\') {
                fmt_buf_append_ch(&b, '\\');
                i += 2;
                continue;
            }
        }
        if (f[i] != '%') {
            fmt_buf_append_ch(&b, f[i]);
            i++;
            continue;
        }
        if (i + 1 < n && f[i + 1] == '%') {
            fmt_buf_append_ch(&b, '%');
            i += 2;
            continue;
        }
        int64_t spec_start = i;
        i++; /* skip '%' */
        while (i < n && (f[i] == '-' || f[i] == '+' || f[i] == ' ' || f[i] == '#' || f[i] == '0')) {
            i++;
        }
        while (i < n && f[i] >= '0' && f[i] <= '9') {
            i++;
        }
        if (i < n && f[i] == '.') {
            i++;
            while (i < n && f[i] >= '0' && f[i] <= '9') {
                i++;
            }
        }
        if (i >= n) {
            fprintf(stderr, "Runtime error: malformed format string: unterminated specifier\n");
            exit(1);
        }
        char conv = f[i++];
        if (arg_idx >= argc) {
            fprintf(stderr, "Runtime error: missing argument for format specifier '%%%c'\n", conv);
            exit(1);
        }
        const SheFmtArg *a = &argv[arg_idx++];
        if (conv == 'v') {
            fmt_append_arg_default(&b, a);
        } else if (conv == 'b') {
            if (a->kind != 2) {
                fprintf(stderr, "Runtime error: format specifier '%%b' expects Bool\n");
                exit(1);
            }
            const char *bs = a->i_val ? "true" : "false";
            fmt_buf_append(&b, bs, strlen(bs));
        } else if (conv == 's') {
            if (a->kind != 3) {
                fprintf(stderr, "Runtime error: format specifier '%%s' expects String\n");
                exit(1);
            }
            size_t spec_len = (size_t)(i - spec_start);
            if (spec_len == 2) {
                const SheString *s = (const SheString *)a->p_val;
                if (s && s->data && s->length > 0) {
                    fmt_buf_append(&b, s->data, (size_t)s->length);
                }
            } else if (spec_len < 32) {
                char cfmt[34];
                memcpy(cfmt, f + spec_start, spec_len);
                cfmt[spec_len] = '\0';
                const SheString *s = (const SheString *)a->p_val;
                const char *cs = (s && s->data) ? s->data : "";
                int needed = snprintf(NULL, 0, cfmt, cs);
                if (needed > 0) {
                    char *tmp = (char *)malloc((size_t)needed + 1);
                    snprintf(tmp, (size_t)needed + 1, cfmt, cs);
                    fmt_buf_append(&b, tmp, (size_t)needed);
                    free(tmp);
                }
            }
        } else if (conv == 'c') {
            if (a->kind != 4 && a->kind != 0) {
                fprintf(stderr, "Runtime error: format specifier '%%c' expects Char or u8\n");
                exit(1);
            }
            char cbuf[4];
            size_t cn = she_utf8_encode((int32_t)a->i_val, cbuf);
            fmt_buf_append(&b, cbuf, cn);
        } else if (conv == 'd' || conv == 'i' || conv == 'u' || conv == 'x' || conv == 'X' || conv == 'o') {
            if (a->kind != 0) {
                fprintf(stderr, "Runtime error: format specifier '%%%c' expects Int\n", conv);
                exit(1);
            }
            size_t prefix_len = (size_t)(i - 1 - spec_start);
            if (prefix_len < 24) {
                char cfmt[32];
                memcpy(cfmt, f + spec_start, prefix_len);
                cfmt[prefix_len] = 'l';
                cfmt[prefix_len + 1] = 'l';
                cfmt[prefix_len + 2] = conv;
                cfmt[prefix_len + 3] = '\0';
                char tmp[128];
                int wrote = snprintf(tmp, sizeof(tmp), cfmt, (long long)a->i_val);
                if (wrote > 0) {
                    if ((size_t)wrote < sizeof(tmp)) {
                        fmt_buf_append(&b, tmp, (size_t)wrote);
                    } else {
                        char *dyn = (char *)malloc((size_t)wrote + 1);
                        if (dyn) {
                            snprintf(dyn, (size_t)wrote + 1, cfmt, (long long)a->i_val);
                            fmt_buf_append(&b, dyn, (size_t)wrote);
                            free(dyn);
                        }
                    }
                }
            }
        } else if (conv == 'f' || conv == 'g' || conv == 'e' || conv == 'F' || conv == 'G' || conv == 'E') {
            if (a->kind != 1) {
                fprintf(stderr, "Runtime error: format specifier '%%%c' expects Double\n", conv);
                exit(1);
            }
            size_t spec_len = (size_t)(i - spec_start);
            if (spec_len < 28) {
                char cfmt[32];
                memcpy(cfmt, f + spec_start, spec_len);
                cfmt[spec_len] = '\0';
                char tmp[128];
                int wrote = snprintf(tmp, sizeof(tmp), cfmt, a->d_val);
                if (wrote > 0) {
                    if ((size_t)wrote < sizeof(tmp)) {
                        fmt_buf_append(&b, tmp, (size_t)wrote);
                    } else {
                        char *dyn = (char *)malloc((size_t)wrote + 1);
                        if (dyn) {
                            snprintf(dyn, (size_t)wrote + 1, cfmt, a->d_val);
                            fmt_buf_append(&b, dyn, (size_t)wrote);
                            free(dyn);
                        }
                    }
                }
            }
        } else {
            fprintf(stderr, "Runtime error: unknown format specifier '%%%c'\n", conv);
            exit(1);
        }
    }
    if (arg_idx < argc) {
        fprintf(stderr, "Runtime error: too many arguments for format string\n");
        exit(1);
    }

    SheString *res = she_str_from_cstr(b.data ? b.data : "", (int64_t)b.len);
    free(b.data);
    return res;
}

void she_printf(const SheString *fmt, int64_t argc, const SheFmtArg *argv) {
    SheString *s = she_sprintf(fmt, argc, argv);
    if (s && s->data && s->length > 0) {
        fwrite(s->data, 1, (size_t)s->length, stdout);
        fflush(stdout);
    }
}

/* ---- OS helpers ---- */

static int64_t g_os_last_code = 0;

SheString *she_os_getenv(const SheString *name) {
    if (!name || !name->data) {
        return NULL;
    }
    const char *v = getenv(name->data);
    if (!v) {
        return NULL;
    }
    return she_str_from_cstr(v, (int64_t)strlen(v));
}

int8_t she_os_setenv(const SheString *name, const SheString *val) {
    if (!name || !name->data || !val || !val->data) {
        return 0;
    }
#ifdef _WIN32
    return _putenv_s(name->data, val->data) == 0 ? 1 : 0;
#else
    return setenv(name->data, val->data, 1) == 0 ? 1 : 0;
#endif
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
    if (!path || !path->data) {
        return 0;
    }
#ifdef _WIN32
    return _chdir(path->data) == 0 ? 1 : 0;
#else
    return chdir(path->data) == 0 ? 1 : 0;
#endif
}

int8_t she_os_mkdir(const SheString *path) {
    if (!path || !path->data) {
        return 0;
    }
#ifdef _WIN32
    return _mkdir(path->data) == 0 ? 1 : 0;
#else
    return mkdir(path->data, 0755) == 0 ? 1 : 0;
#endif
}

int8_t she_os_remove(const SheString *path) {
    if (!path || !path->data) {
        return 0;
    }
    return remove(path->data) == 0 ? 1 : 0;
}

int8_t she_os_rename(const SheString *old_path, const SheString *new_path) {
    if (!old_path || !old_path->data || !new_path || !new_path->data) {
        return 0;
    }
    return rename(old_path->data, new_path->data) == 0 ? 1 : 0;
}

SheList *she_os_listdir(const SheString *path) {
    SheList *list = she_list_new((int64_t)sizeof(SheString *), 0);
    if (!path || !path->data) {
        return list;
    }
#ifdef _WIN32
    size_t plen = strlen(path->data);
    char *pattern = (char *)malloc(plen + 4);
    memcpy(pattern, path->data, plen);
    if (plen > 0 && (pattern[plen - 1] == '/' || pattern[plen - 1] == '\\')) {
        strcpy(pattern + plen, "*");
    } else {
        strcpy(pattern + plen, "\\*");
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
    if (!path || !path->data) {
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
    if (!path || !path->data) {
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
#else
    return she_str_from_cstr("unknown", 7);
#endif
}

SheString *she_os_arch(void) {
#if defined(__aarch64__) || defined(_M_ARM64)
    return she_str_from_cstr("arm64", 5);
#elif defined(__x86_64__) || defined(_M_X64)
    return she_str_from_cstr("x86_64", 6);
#else
    return she_str_from_cstr("unknown", 7);
#endif
}

int64_t she_os_exec(const SheString *cmd) {
    if (!cmd || !cmd->data) {
        return -1;
    }
#ifdef _WIN32
    she_gc_enter_blocking();
    int st = system(cmd->data);
    she_gc_leave_blocking();
    if (st < 0) {
        return -1;
    }
    return (int64_t)st;
#else
    char *argv[] = { (char *)"sh", (char *)"-c", (char *)cmd->data, NULL };
    pid_t pid = -1;
    if (posix_spawn(&pid, "/bin/sh", NULL, NULL, argv, environ) != 0) {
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

int64_t she_os_exec_parallel(const SheList *cmds) {
    if (!cmds || cmds->count <= 0) {
        return 0;
    }
    int64_t n = cmds->count;
    SheString **items = (SheString **)(void *)cmds->data;
#ifdef _WIN32
    HANDLE *procs = (HANDLE *)malloc((size_t)n * sizeof(HANDLE));
    if (!procs) return -1;
    int64_t rc = 0;
    for (int64_t i = 0; i < n; i++) {
        SheString *cmd = items[i];
        const char *cstr = (cmd && cmd->data) ? cmd->data : "";
        size_t clen = strlen(cstr);
        char *cmdline = (char *)malloc(clen + 16);
        if (!cmdline) { procs[i] = NULL; rc = -1; continue; }
        memcpy(cmdline, "cmd.exe /c ", 11);
        memcpy(cmdline + 11, cstr, clen + 1);
        STARTUPINFOA si;
        PROCESS_INFORMATION pi;
        ZeroMemory(&si, sizeof(si));
        si.cb = sizeof(si);
        ZeroMemory(&pi, sizeof(pi));
        if (!CreateProcessA(NULL, cmdline, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
            procs[i] = NULL;
            rc = -1;
        } else {
            CloseHandle(pi.hThread);
            procs[i] = pi.hProcess;
        }
        free(cmdline);
    }
    she_gc_enter_blocking();
    for (int64_t i = 0; i < n; i++) {
        if (procs[i]) {
            WaitForSingleObject(procs[i], INFINITE);
            DWORD code = 0;
            if (GetExitCodeProcess(procs[i], &code)) {
                if (code != 0 && rc == 0) rc = (int64_t)code;
            } else if (rc == 0) {
                rc = -1;
            }
            CloseHandle(procs[i]);
        }
    }
    she_gc_leave_blocking();
    free(procs);
    return rc;
#else
    pid_t *pids = (pid_t *)malloc((size_t)n * sizeof(pid_t));
    if (!pids) return -1;
    int64_t rc = 0;
    for (int64_t i = 0; i < n; i++) {
        SheString *cmd = items[i];
        const char *cstr = (cmd && cmd->data) ? cmd->data : "";
        char *argv[] = { (char *)"sh", (char *)"-c", (char *)cstr, NULL };
        pid_t pid = -1;
        if (posix_spawn(&pid, "/bin/sh", NULL, NULL, argv, environ) != 0) {
            pids[i] = -1;
            rc = -1;
        } else {
            pids[i] = pid;
        }
    }
    she_gc_enter_blocking();
    for (int64_t i = 0; i < n; i++) {
        if (pids[i] > 0) {
            int st = 0;
            if (waitpid(pids[i], &st, 0) < 0) {
                if (rc == 0) rc = -1;
            } else if (WIFEXITED(st)) {
                int code = WEXITSTATUS(st);
                if (code != 0 && rc == 0) rc = (int64_t)code;
            } else if (rc == 0) {
                rc = -1;
            }
        }
    }
    she_gc_leave_blocking();
    free(pids);
    return rc;
#endif
}

SheString *she_os_exec_capture(const SheString *cmd) {
    if (!cmd || !cmd->data) {
        g_os_last_code = -1;
        return she_str_from_cstr("", 0);
    }
#ifdef _WIN32
    FILE *fp = _popen(cmd->data, "rb");
#else
    FILE *fp = popen(cmd->data, "r");
#endif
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
}

int64_t she_os_last_exit_code(void) {
    return g_os_last_code;
}

static void she_thread_run_common(void *arg) {
    volatile int stack_anchor = 0;
    SheThreadRecord *rec = (SheThreadRecord *)calloc(1, sizeof(SheThreadRecord));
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
        SheFiber *f = g_sched.all_head;
        while (f != NULL) {
            SheFiber *nxt = f->next_all;
            if (f != &g_sched.main_fiber) {
                free(f->stack_base);
                free(f);
            }
            f = nxt;
        }
        for (int i = 0; i < g_sched.free_stack_count; i++) {
            free(g_sched.free_stacks[i]);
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
    g_active_threads--;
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
    g_multithreaded = true;
    she_gc_sync_ensure();
    SheThreadArg *ta = (SheThreadArg *)malloc(sizeof(SheThreadArg));
    ta->closure = (SheClosure *)closure_ptr;
    she_mutex_lock(&g_gc_lock);
    while (g_gc_requested) {
        gc_safepoint_locked();
    }
    ta->next = g_thread_args;
    g_thread_args = ta;
    g_active_threads++;
    she_mutex_unlock(&g_gc_lock);
#ifdef _WIN32
    ta->tid = CreateThread(NULL, 4 * 1024 * 1024, she_thread_entry, ta, 0, NULL);
    bool failed = (ta->tid == NULL);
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
    she_gc_enter_blocking();
#ifdef _WIN32
    WaitForSingleObject(ta->tid, INFINITE);
    CloseHandle(ta->tid);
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
#ifdef _WIN32
    CRITICAL_SECTION *m = (CRITICAL_SECTION *)malloc(sizeof(CRITICAL_SECTION));
    InitializeCriticalSection(m);
    return (int64_t)(intptr_t)m;
#else
    pthread_mutex_t *m = (pthread_mutex_t *)malloc(sizeof(pthread_mutex_t));
    pthread_mutex_init(m, NULL);
    return (int64_t)(intptr_t)m;
#endif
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

int64_t she_atomic_new(int64_t val) {
    int64_t *p = (int64_t *)she_alloc(sizeof(int64_t));
    *p = val;
    return (int64_t)(intptr_t)p;
}

int64_t she_atomic_load(int64_t handle) {
    if (handle == 0) {
        return 0;
    }
    return __atomic_load_n((int64_t *)(intptr_t)handle, __ATOMIC_SEQ_CST);
}

void she_atomic_store(int64_t handle, int64_t val) {
    if (handle == 0) {
        return;
    }
    __atomic_store_n((int64_t *)(intptr_t)handle, val, __ATOMIC_SEQ_CST);
}

int64_t she_atomic_add(int64_t handle, int64_t delta) {
    if (handle == 0) {
        return 0;
    }
    return __atomic_add_fetch((int64_t *)(intptr_t)handle, delta, __ATOMIC_SEQ_CST);
}

int8_t she_atomic_cas(int64_t handle, int64_t expected, int64_t desired) {
    if (handle == 0) {
        return 0;
    }
    int64_t exp = expected;
    return __atomic_compare_exchange_n((int64_t *)(intptr_t)handle, &exp, desired, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST) ? 1 : 0;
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

static volatile int g_prog_active = 0;
static char g_prog_msg[256] = "";
static int64_t g_prog_start_ms = 0;
static int g_prog_thread_started = 0;
#ifdef _WIN32
static CRITICAL_SECTION g_prog_lock;
static INIT_ONCE g_prog_lock_once = INIT_ONCE_STATIC_INIT;
static HANDLE g_prog_thread = NULL;
static BOOL CALLBACK prog_lock_init_cb(PINIT_ONCE once, PVOID param, PVOID *ctx) {
    (void)once; (void)param; (void)ctx;
    InitializeCriticalSection(&g_prog_lock);
    return TRUE;
}
static void prog_lock(void) {
    InitOnceExecuteOnce(&g_prog_lock_once, prog_lock_init_cb, NULL, NULL);
    EnterCriticalSection(&g_prog_lock);
}
static void prog_unlock(void) {
    LeaveCriticalSection(&g_prog_lock);
}
#else
static pthread_mutex_t g_prog_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_t g_prog_thread;
static void prog_lock(void) { pthread_mutex_lock(&g_prog_lock); }
static void prog_unlock(void) { pthread_mutex_unlock(&g_prog_lock); }
#endif

static void prog_copy_msg(const SheString *msg) {
    if (!msg || !msg->data) {
        g_prog_msg[0] = '\0';
        return;
    }
    size_t n = (size_t)msg->length;
    if (n >= sizeof(g_prog_msg)) {
        n = sizeof(g_prog_msg) - 1;
    }
    memcpy(g_prog_msg, msg->data, n);
    g_prog_msg[n] = '\0';
}

#ifdef _WIN32
static DWORD WINAPI she_progress_worker(LPVOID arg) {
#else
static void *she_progress_worker(void *arg) {
#endif
    (void)arg;
    static const char *frames[10] = {
        "\xe2\xa0\x8b", "\xe2\xa0\x99", "\xe2\xa0\xb9", "\xe2\xa0\xb8", "\xe2\xa0\xbc",
        "\xe2\xa0\xb4", "\xe2\xa0\xa6", "\xe2\xa0\xa7", "\xe2\xa0\x87", "\xe2\xa0\x8f"
    };
    int frame = 0;
    for (;;) {
        prog_lock();
        if (!g_prog_active) {
            prog_unlock();
            break;
        }
        char msg_copy[256];
        memcpy(msg_copy, g_prog_msg, sizeof(msg_copy));
        int64_t elapsed_ms = she_time_now_ms() - g_prog_start_ms;
        prog_unlock();

        int64_t tenths = elapsed_ms / 100;
        fprintf(stderr, "\r\x1b[2K\x1b[36m%s\x1b[0m %s \x1b[2m(%lld.%llds)\x1b[0m",
                frames[frame % 10], msg_copy, (long long)(tenths / 10), (long long)(tenths % 10));
        fflush(stderr);
        frame++;
        she_time_sleep_ms(80);
    }
#ifdef _WIN32
    return 0;
#else
    return NULL;
#endif
}

void she_progress_start(const SheString *msg) {
    she_progress_stop();
    prog_lock();
    prog_copy_msg(msg);
    g_prog_start_ms = she_time_now_ms();
    g_prog_active = 1;
#ifdef _WIN32
    g_prog_thread = CreateThread(NULL, 0, she_progress_worker, NULL, 0, NULL);
    g_prog_thread_started = (g_prog_thread != NULL);
#else
    g_prog_thread_started = (pthread_create(&g_prog_thread, NULL, she_progress_worker, NULL) == 0);
#endif
    prog_unlock();
}

void she_progress_update(const SheString *msg) {
    prog_lock();
    prog_copy_msg(msg);
    prog_unlock();
}

void she_progress_stop(void) {
    prog_lock();
    int was_started = g_prog_thread_started;
    g_prog_active = 0;
    g_prog_thread_started = 0;
    prog_unlock();
    if (was_started) {
#ifdef _WIN32
        WaitForSingleObject(g_prog_thread, INFINITE);
        CloseHandle(g_prog_thread);
        g_prog_thread = NULL;
#else
        pthread_join(g_prog_thread, NULL);
#endif
        fprintf(stderr, "\r\x1b[2K");
        fflush(stderr);
    }
}

int64_t she_dl_open(const char *path) {
    if (!path) return 0;
#ifdef _WIN32
    HMODULE h = LoadLibraryA(path);
    return (int64_t)(uintptr_t)h;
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
#else
    void *p = dlsym((void *)(uintptr_t)handle, name);
    return (int64_t)(uintptr_t)p;
#endif
}

void she_dl_close(int64_t handle) {
    if (handle == 0) return;
#ifdef _WIN32
    FreeLibrary((HMODULE)(uintptr_t)handle);
#else
    dlclose((void *)(uintptr_t)handle);
#endif
}

const char *she_dl_error(void) {
#ifdef _WIN32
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
