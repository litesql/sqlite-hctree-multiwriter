//go:build cgo

// Package multiwriter compiles the sqlite-multiwriter C engine via CGo and
// auto-registers the "multiwriter" VFS and extension functions on the
// github.com/litesql/go-sqlite3-hctree ("sqlite3") database/sql driver.
//
// Blank-import this package to enable multi-writer SQLite connections:
//
//	import (
//		"database/sql"
//
//		_ "github.com/litesql/go-sqlite3-hctree"
//		_ "github.com/litesql/sqlite-hctree-multiwriter/cgo"
//	)
package multiwriter

/*
#cgo CFLAGS: -std=gnu11 -O2 -w
#cgo CFLAGS: -I${SRCDIR}/../src -I${SRCDIR}/../third_party/sqlite
#cgo CFLAGS: -DSQLITE_DISABLE_PAGECACHE_OVERFLOW_STATS
#cgo linux CFLAGS: -D_GNU_SOURCE
#cgo android CFLAGS: -D_GNU_SOURCE
#cgo windows CFLAGS: -D_FILE_OFFSET_BITS=64 -D__USE_MINGW_ANSI_STDIO=1

#cgo linux LDFLAGS: -lpthread -lm -ldl
#cgo android LDFLAGS: -lm -ldl -llog
#cgo darwin LDFLAGS: -lpthread -lm -Wl,-undefined,dynamic_lookup
#cgo windows LDFLAGS: -lpthread
#cgo freebsd openbsd netbsd dragonfly solaris LDFLAGS: -lpthread -lm

const char *mw_version(void);
int mw_cgo_register(int make_default);
*/
import "C"

import (
	"errors"
	"fmt"
	"strings"
	"sync"

	"github.com/litesql/go-sqlite3-hctree"
)

var (
	registerMu        sync.Mutex
	registered        bool
	registeredDefault bool
)

func init() {
	if err := Register(false); err != nil {
		panic(err)
	}
}

// Register installs the sqlite-multiwriter auto-extension and registers the
// "multiwriter" VFS on github.com/litesql/go-sqlite3-hctree.
//
// Register(false) is called automatically during package initialization.
// Calling Register(true) promotes "multiwriter" to the default VFS for all
// SQLite connections in this process. Register is safe for concurrent use and
// idempotent.
func Register(makeDefault bool) error {
	registerMu.Lock()
	defer registerMu.Unlock()

	if registered && (!makeDefault || registeredDefault) {
		return nil
	}

	cDefault := C.int(0)
	if makeDefault {
		cDefault = 1
	}
	if rc := C.mw_cgo_register(cDefault); rc != 0 {
		return fmt.Errorf("multiwriter: cgo registration failed: rc=%d", int(rc))
	}

	registered = true
	if makeDefault {
		registeredDefault = true
	}
	return nil
}

// Version returns the sqlite-multiwriter engine version string (for example, "0.7.0").
func Version() string {
	return C.GoString(C.mw_version())
}

// IsBusy reports whether err is a SQLite busy or snapshot-conflict error
// (such as SQLITE_BUSY or SQLITE_BUSY_SNAPSHOT) that the application should
// handle by rolling back and retrying the whole transaction.
func IsBusy(err error) bool {
	if err == nil {
		return false
	}
	var serr sqlite3.Error
	if errors.As(err, &serr) {
		if serr.Code == sqlite3.ErrBusy || serr.ExtendedCode == sqlite3.ErrBusySnapshot {
			return true
		}
	}
	var errno sqlite3.ErrNo
	if errors.As(err, &errno) && errno == sqlite3.ErrBusy {
		return true
	}
	var extErrno sqlite3.ErrNoExtended
	if errors.As(err, &extErrno) && (extErrno == sqlite3.ErrBusySnapshot || sqlite3.ErrNo(extErrno&0xff) == sqlite3.ErrBusy) {
		return true
	}
	msg := err.Error()
	return strings.Contains(msg, "SQLITE_BUSY") || strings.Contains(msg, "database is locked")
}
