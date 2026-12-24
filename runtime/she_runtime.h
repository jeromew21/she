#pragma once

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct SheString {
    int64_t length;
    char *data; /* always null-terminated */
} SheString;

typedef struct SheList {
    int64_t count;
    int64_t capacity;
    int64_t elem_size;
    uint8_t *data;
} SheList;

typedef struct SheSlice {
    void *owner;
    int64_t offset;
    int64_t len;
    int64_t elem_size;
    int64_t owner_is_list;
} SheSlice;

/* GC lifecycle & root registration */
void she_gc_init(void *stack_bottom);
void she_gc_register_global(void *global_slot_addr);
void she_gc_collect(void);
int64_t she_gc_count(void);
void she_gc_shutdown(void);

/* Memory allocation (GC-managed) */
void *she_alloc(int64_t size);

/* Strings (GC-managed) */
SheString *she_str_from_cstr(const char *s, int64_t len);
SheString *she_str_concat(const SheString *a, const SheString *b);
int8_t she_str_eq(const SheString *a, const SheString *b);
int64_t she_str_len(const SheString *s);
SheString *she_str_at(const SheString *s, int64_t idx);
SheString *she_str_slice(const SheString *s, int64_t start, int64_t end);
int64_t she_str_index_of(const SheString *s, const SheString *sub);
int64_t she_str_index_of_from(const SheString *s, const SheString *sub, int64_t start);
int64_t she_str_charcode(const SheString *s);
int64_t she_str_byte_at(const SheString *s, int64_t idx);
SheString *she_str_join(const SheList *parts, const SheString *sep);
SheString *she_str_from_charcode(int64_t code);

/* String formatting */
SheString *she_int_to_str(int64_t v);
const char *she_str_from_int(int64_t v);
SheString *she_double_to_str(double v);
SheString *she_bool_to_str(int8_t v);

/* Lists (GC-managed) */
SheList *she_list_new(int64_t elem_size, int64_t initial_count);
void she_list_append(SheList *list, const void *elem_ptr);
void she_list_get(const SheList *list, int64_t idx, void *out_ptr, int64_t line);
void she_list_set(SheList *list, int64_t idx, const void *in_ptr, int64_t line);
SheList *she_list_slice(const SheList *list, int64_t start, int64_t end);
void she_list_delete(SheList *list, int64_t idx);
int64_t she_list_len(const SheList *list);

/* Zero-copy GC-safe Slices */
SheSlice *she_slice_from_list(SheList *list, int64_t start, int64_t end);
SheSlice *she_slice_from_buf(void *owner, int64_t total_len, int64_t elem_size, int64_t start, int64_t end);
SheSlice *she_slice_sub(const SheSlice *src, int64_t start, int64_t end);
int64_t she_slice_len(const SheSlice *s);
void *she_slice_elem_ptr(const SheSlice *s, int64_t idx, int64_t line);

/* I/O & builtins */
void she_print_str(const SheString *s);
void she_print_int(int64_t v);
void she_print_double(double v);
void she_print_bool(int8_t v);
void she_print_newline(void);
SheString *she_input(void);
int64_t she_parse_int_str(const SheString *s);
double she_parse_double_str(const SheString *s);
void she_exit(int64_t code);

/* Filesystem, time, & system builtins */
SheString *she_fs_read_file(const SheString *path);
int8_t she_fs_write_file(const SheString *path, const SheString *content);
SheList *she_fs_read_bytes(const SheString *path);
int8_t she_fs_write_bytes(const SheString *path, const SheList *bytes);
int8_t she_fs_exists(const SheString *path);
int64_t she_fs_mtime(const SheString *path);
int64_t she_fs_append_file(const char *path, const char *content);
int64_t she_fs_file_size(const char *path);

/* Binary serialization helpers */
int64_t she_double_to_bits(double v);
double she_bits_to_double(int64_t bits);
void she_bin_write_i64(SheList *bytes, int64_t v);
int64_t she_bin_read_i64(const SheList *bytes, int64_t *pos);
int64_t she_bin_read_count(const SheList *bytes, int64_t *pos);
void she_bin_write_double(SheList *bytes, double v);
double she_bin_read_double(const SheList *bytes, int64_t *pos);
void she_bin_write_bool(SheList *bytes, int8_t v);
int8_t she_bin_read_bool(const SheList *bytes, int64_t *pos);
void she_bin_write_str(SheList *bytes, const SheString *s);
SheString *she_bin_read_str(const SheList *bytes, int64_t *pos);
int64_t she_time_now_ms(void);
void she_time_sleep_ms(int64_t ms);
void she_set_args(int32_t argc, char **argv);
SheList *she_sys_args(void);
int64_t she_hash_str(const SheString *s);

/* Cooperative / M:N Fiber Scheduler & Wait Queues */
int64_t she_fiber_spawn(void *closure_ptr);
void she_fiber_join(int64_t handle);
void she_fiber_yield(void);
int64_t she_waitq_new(void);
void she_waitq_wait(int64_t wq_handle);
void she_waitq_wake_one(int64_t wq_handle);
void she_waitq_wake_all(int64_t wq_handle);
int64_t she_thread_spawn(void *closure_ptr);
void she_thread_join(int64_t handle);
int64_t she_sync_mutex_new(void);
void she_sync_mutex_lock(int64_t handle);
void she_sync_mutex_unlock(int64_t handle);
int64_t she_atomic_new(int64_t val);
int64_t she_atomic_load(int64_t handle);
void she_atomic_store(int64_t handle, int64_t val);
int64_t she_atomic_add(int64_t handle, int64_t delta);
int8_t she_atomic_cas(int64_t handle, int64_t expected, int64_t desired);

/* Non-blocking TCP networking (fiber-aware) */
int64_t she_net_listen(const SheString *host, int64_t port);
int64_t she_net_listen_port(int64_t listen_fd);
int64_t she_net_accept(int64_t listen_fd);
int64_t she_net_connect(const SheString *host, int64_t port);
SheString *she_net_read(int64_t fd, int64_t max_bytes);
int64_t she_net_write(int64_t fd, const SheString *data);
void she_net_close(int64_t fd);
int64_t she_tls_connect(const SheString *host, int64_t port);
SheString *she_tls_read(int64_t handle, int64_t max_bytes);
int64_t she_tls_write(int64_t handle, const SheString *data);
void she_tls_close(int64_t handle);
int64_t she_udp_bind(const SheString *host, int64_t port);
int64_t she_udp_open(void);
int64_t she_udp_send(int64_t fd, const SheString *host, int64_t port, const SheString *data);
SheList *she_udp_recv(int64_t fd, int64_t max_bytes);

/* Formatting (printf / sprintf) */
typedef struct SheFmtArg {
    int64_t kind; /* 0=int, 1=double, 2=bool, 3=str */
    int64_t i_val;
    double d_val;
    const void *p_val;
} SheFmtArg;

SheString *she_sprintf(const SheString *fmt, int64_t argc, const SheFmtArg *argv);
void she_printf(const SheString *fmt, int64_t argc, const SheFmtArg *argv);

/* OS helpers */
SheString *she_os_getenv(const SheString *name);
int8_t she_os_setenv(const SheString *name, const SheString *val);
SheString *she_os_cwd(void);
int8_t she_os_chdir(const SheString *path);
int8_t she_os_mkdir(const SheString *path);
int8_t she_os_remove(const SheString *path);
int8_t she_os_rename(const SheString *old_path, const SheString *new_path);
SheList *she_os_listdir(const SheString *path);
int8_t she_os_is_dir(const SheString *path);
int8_t she_os_is_file(const SheString *path);
int64_t she_os_pid(void);
SheString *she_os_platform(void);
SheString *she_os_arch(void);
int64_t she_os_exec(const SheString *cmd);
int64_t she_os_exec_parallel(const SheList *cmds);
SheString *she_os_exec_capture(const SheString *cmd);
int64_t she_os_last_exit_code(void);

/* TTY & build progress helpers */
int8_t she_stderr_isatty(void);
void she_eprint(const SheString *s);
void she_progress_start(const SheString *msg);
void she_progress_update(const SheString *msg);
void she_progress_stop(void);

/* Dynamic library loading (hot reload) */
int64_t she_dl_open(const char *path);
int64_t she_dl_sym(int64_t handle, const char *name);
void she_dl_close(int64_t handle);
const char *she_dl_error(void);
int64_t she_dl_call1(int64_t fn_addr, void *arg0);

#ifdef __cplusplus
}
#endif
