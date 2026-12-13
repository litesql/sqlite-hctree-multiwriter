//go:build darwin && (amd64 || arm64)

package multiwriter

import (
	"os"
	"path/filepath"
	"testing"
	"unsafe"

	"golang.org/x/sys/unix"
	"modernc.org/libc"
	libc_dirent "modernc.org/libc/dirent"
	libc_pthread "modernc.org/libc/pthread"
	libc_stat "modernc.org/libc/sys/stat"
)

// Compile-time ABI layout checks against golang.org/x/sys/unix and modernc.org/libc.
const (
	_ = uint(unsafe.Sizeof(stat{}) - unsafe.Sizeof(unix.Stat_t{}))
	_ = uint(unsafe.Sizeof(unix.Stat_t{}) - unsafe.Sizeof(stat{}))
	_ = uint(unsafe.Sizeof(stat{}) - unsafe.Sizeof(libc_stat.Stat{}))
	_ = uint(unsafe.Offsetof(stat{}.Fst_dev) - unsafe.Offsetof(unix.Stat_t{}.Dev))
	_ = uint(unsafe.Offsetof(stat{}.Fst_mode) - unsafe.Offsetof(unix.Stat_t{}.Mode))
	_ = uint(unsafe.Offsetof(stat{}.Fst_ino) - unsafe.Offsetof(unix.Stat_t{}.Ino))
	_ = uint(unsafe.Offsetof(stat{}.Fst_size) - unsafe.Offsetof(unix.Stat_t{}.Size))

	_ = uint(unsafe.Sizeof(flock{}) - unsafe.Sizeof(unix.Flock_t{}))
	_ = uint(unsafe.Sizeof(unix.Flock_t{}) - unsafe.Sizeof(flock{}))
	_ = uint(unsafe.Offsetof(flock{}.Fl_start) - unsafe.Offsetof(unix.Flock_t{}.Start))
	_ = uint(unsafe.Offsetof(flock{}.Fl_len) - unsafe.Offsetof(unix.Flock_t{}.Len))
	_ = uint(unsafe.Offsetof(flock{}.Fl_pid) - unsafe.Offsetof(unix.Flock_t{}.Pid))
	_ = uint(unsafe.Offsetof(flock{}.Fl_type) - unsafe.Offsetof(unix.Flock_t{}.Type))
	_ = uint(unsafe.Offsetof(flock{}.Fl_whence) - unsafe.Offsetof(unix.Flock_t{}.Whence))

	_ = uint(unsafe.Sizeof(fstore_t{}) - unsafe.Sizeof(unix.Fstore_t{}))
	_ = uint(unsafe.Sizeof(unix.Fstore_t{}) - unsafe.Sizeof(fstore_t{}))

	_ = uint(unsafe.Sizeof(dirent{}) - unsafe.Sizeof(libc_dirent.Dirent{}))
	_ = uint(unsafe.Sizeof(libc_dirent.Dirent{}) - unsafe.Sizeof(dirent{}))
	_ = uint(unsafe.Offsetof(dirent{}.Fd_name) - unsafe.Offsetof(libc_dirent.Dirent{}.Fd_name))

	_ = uint(unsafe.Sizeof(timespec{}) - unsafe.Sizeof(unix.Timespec{}))
	_ = uint(unsafe.Sizeof(unix.Timespec{}) - unsafe.Sizeof(timespec{}))

	_ = uint(unsafe.Sizeof(iovec{}) - unsafe.Sizeof(unix.Iovec{}))
	_ = uint(unsafe.Sizeof(unix.Iovec{}) - unsafe.Sizeof(iovec{}))

	_ = uint(unsafe.Sizeof(pthread_mutex_t{}) - unsafe.Sizeof(libc_pthread.Pthread_mutex_t{}))
	_ = uint(unsafe.Sizeof(libc_pthread.Pthread_mutex_t{}) - unsafe.Sizeof(pthread_mutex_t{}))
	_ = uint(unsafe.Sizeof(pthread_cond_t{}) - unsafe.Sizeof(libc_pthread.Pthread_cond_t{}))
	_ = uint(unsafe.Sizeof(libc_pthread.Pthread_cond_t{}) - unsafe.Sizeof(pthread_cond_t{}))
	_ = uint(unsafe.Sizeof(pthread_once_t{}) - unsafe.Sizeof(libc_pthread.Pthread_once_t{}))
	_ = uint(unsafe.Sizeof(libc_pthread.Pthread_once_t{}) - unsafe.Sizeof(pthread_once_t{}))
)

func TestDarwinOSShimHelpers(t *testing.T) {
	tls := libc.NewTLS()
	defer tls.Close()

	hay, err := libc.CString("CREATE TABLE Foo")
	if err != nil {
		t.Fatal(err)
	}
	defer libc.Xfree(tls, hay)
	needle, err := libc.CString("table")
	if err != nil {
		t.Fatal(err)
	}
	defer libc.Xfree(tls, needle)

	got := strcasestr(tls, hay, needle)
	if got != hay+7 {
		t.Fatalf("strcasestr() = %#x, want %#x", got, hay+7)
	}

	dir := t.TempDir()
	fp := filepath.Join(dir, "pwritev.bin")
	f, err := os.OpenFile(fp, os.O_CREATE|os.O_RDWR, 0o600)
	if err != nil {
		t.Fatal(err)
	}
	defer f.Close()

	b1, err := libc.CString("hello-")
	if err != nil {
		t.Fatal(err)
	}
	defer libc.Xfree(tls, b1)
	b2, err := libc.CString("darwin")
	if err != nil {
		t.Fatal(err)
	}
	defer libc.Xfree(tls, b2)

	vecs := libc.Xcalloc(tls, 2, uint64(unsafe.Sizeof(iovec{})))
	if vecs == 0 {
		t.Fatal("calloc failed")
	}
	defer libc.Xfree(tls, vecs)

	s := unsafe.Slice((*iovec)(unsafe.Pointer(vecs)), 2)
	s[0] = iovec{Fiov_base: b1, Fiov_len: 6}
	s[1] = iovec{Fiov_base: b2, Fiov_len: 6}

	if n := pwritev(tls, int32(f.Fd()), vecs, 2, 0); n != 12 {
		t.Fatalf("pwritev() = %d, want 12", n)
	}
	data, err := os.ReadFile(fp)
	if err != nil {
		t.Fatal(err)
	}
	if string(data) != "hello-darwin" {
		t.Fatalf("pwritev content = %q, want %q", string(data), "hello-darwin")
	}
}
