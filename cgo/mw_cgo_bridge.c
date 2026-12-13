//go:build cgo

#include <stdatomic.h>
#include <stdlib.h>

typedef struct sqlite3 sqlite3;
typedef struct sqlite3_api_routines sqlite3_api_routines;

extern int sqlite3_auto_extension(void (*xEntryPoint)(void));
extern int sqlite3_open(const char *filename, sqlite3 **ppDb);
extern int sqlite3_close(sqlite3 *db);

#define MW_CGO_SQLITE_OK                  0
#define MW_CGO_SQLITE_ERROR               1
#define MW_CGO_SQLITE_OK_LOAD_PERMANENTLY 256

static _Atomic int mw_cgo_make_default = 0;
static _Atomic int mw_cgo_ext_installed = 0;

#ifdef MW_LOADABLE

extern int sqlite3_multiwriter_init(sqlite3 *db, char **pzErrMsg, const sqlite3_api_routines *pApi);
extern int sqlite3_multiwriter_default_init(sqlite3 *db, char **pzErrMsg, const sqlite3_api_routines *pApi);

static int mw_cgo_auto_init(sqlite3 *db, char **pzErrMsg, const sqlite3_api_routines *pApi) {
    if (pApi == NULL) {
        return MW_CGO_SQLITE_ERROR;
    }
    int rc = atomic_load_explicit(&mw_cgo_make_default, memory_order_acquire)
        ? sqlite3_multiwriter_default_init(db, pzErrMsg, pApi)
        : sqlite3_multiwriter_init(db, pzErrMsg, pApi);
    // sqlite3_multiwriter_init returns SQLITE_OK_LOAD_PERMANENTLY (256) for
    // load_extension(), whereas sqlite3AutoLoadExtensions stops iterating
    // subsequent auto-extensions (including mw_connection_init, which installs
    // the trace hook required by DDL barriers, mw_spec and mw_rebase) whenever
    // an entry returns non-zero.
    if (rc == MW_CGO_SQLITE_OK_LOAD_PERMANENTLY) {
        return MW_CGO_SQLITE_OK;
    }
    return rc;
}

#else

#include "multiwriter.h"

static void mw_cgo_sql_version(sqlite3_context *ctx, int argc, sqlite3_value **argv) {
    (void)argc;
    (void)argv;
    sqlite3_result_text(ctx, MW_VERSION, -1, SQLITE_STATIC);
}

static void mw_cgo_sql_version_number(sqlite3_context *ctx, int argc, sqlite3_value **argv) {
    (void)argc;
    (void)argv;
    sqlite3_result_int(ctx, MW_VERSION_NUMBER);
}

static int mw_cgo_auto_init(sqlite3 *db, char **pzErrMsg, const sqlite3_api_routines *pApi) {
    (void)pzErrMsg;
    (void)pApi;
    int make_default = atomic_load_explicit(&mw_cgo_make_default, memory_order_acquire);
    int vrc = mw_vfs_register(make_default);
    if (vrc != SQLITE_OK) {
        return vrc;
    }
    int rc = sqlite3_create_function(db, "mw_version", 0, SQLITE_UTF8 | SQLITE_DETERMINISTIC, NULL, mw_cgo_sql_version, NULL, NULL);
    if (rc == SQLITE_OK) {
        rc = sqlite3_create_function(db, "mw_version_number", 0, SQLITE_UTF8 | SQLITE_DETERMINISTIC, NULL, mw_cgo_sql_version_number, NULL, NULL);
    }
    return rc;
}

#endif

int mw_cgo_register(int make_default) {
    // Workaround for admit_mu vs gate_closing deadlock in sqlite-multiwriter
    // when synchronous < FULL (go-sqlite3-hctree defaults to synchronous=NORMAL)
    // and concurrent writers > admit_cap (min(nproc, 16)).
    if (getenv("MW_ADMIT") == NULL) {
#ifdef _WIN32
        _putenv_s("MW_ADMIT", "0");
#else
        setenv("MW_ADMIT", "0", 0);
#endif
    }

    if (make_default) {
        atomic_store_explicit(&mw_cgo_make_default, 1, memory_order_release);
    }

    if (!atomic_load_explicit(&mw_cgo_ext_installed, memory_order_acquire)) {
        int rc = sqlite3_auto_extension((void (*)(void))mw_cgo_auto_init);
        if (rc != MW_CGO_SQLITE_OK) {
            return rc;
        }
        atomic_store_explicit(&mw_cgo_ext_installed, 1, memory_order_release);
    }

    // Open and close an in-memory handle once so sqlite3_auto_extension fires
    // immediately, populating sqlite3_api and registering the "multiwriter" VFS
    // before any user connection opens with ?vfs=multiwriter.
    sqlite3 *db = NULL;
    int rc = sqlite3_open(":memory:", &db);
    if (db != NULL) {
        sqlite3_close(db);
    }
    return rc;
}
