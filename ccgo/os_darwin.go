//go:build darwin && (amd64 || arm64)

package multiwriter

import (
	"errors"
	"unsafe"

	"golang.org/x/sys/unix"
	"modernc.org/libc"
)

func setDarwinErrno(tls *libc.TLS, err error) {
	var errno unix.Errno
	if errors.As(err, &errno) {
		*(*int32)(unsafe.Pointer(libc.X__error(tls))) = int32(errno)
		return
	}
	*(*int32)(unsafe.Pointer(libc.X__error(tls))) = int32(unix.EIO)
}

func mw_darwin_fcntl(tls *libc.TLS, fd int32, cmd int32, args uintptr) int32 {
	switch cmd {
	case int32(unix.F_GETLK), int32(unix.F_SETLK), int32(unix.F_SETLKW):
		p := *(*uintptr)(unsafe.Pointer(args))
		if err := unix.FcntlFlock(uintptr(fd), int(cmd), (*unix.Flock_t)(unsafe.Pointer(p))); err != nil {
			setDarwinErrno(tls, err)
			return -1
		}
		return 0
	case int32(unix.F_PREALLOCATE):
		p := *(*uintptr)(unsafe.Pointer(args))
		if err := unix.FcntlFstore(uintptr(fd), int(cmd), (*unix.Fstore_t)(unsafe.Pointer(p))); err != nil {
			setDarwinErrno(tls, err)
			return -1
		}
		return 0
	case int32(unix.F_FULLFSYNC), int32(unix.F_GETFD), int32(unix.F_GETFL):
		r, err := unix.FcntlInt(uintptr(fd), int(cmd), 0)
		if err != nil {
			setDarwinErrno(tls, err)
			return -1
		}
		return int32(r)
	case int32(unix.F_SETFD), int32(unix.F_SETFL):
		arg := *(*int32)(unsafe.Pointer(args))
		r, err := unix.FcntlInt(uintptr(fd), int(cmd), int(arg))
		if err != nil {
			setDarwinErrno(tls, err)
			return -1
		}
		return int32(r)
	default:
		return libc.Xfcntl(tls, fd, cmd, args)
	}
}

func msync(tls *libc.TLS, addr uintptr, length size_t, flags int32) int32 {
	if length == 0 {
		return 0
	}
	b := unsafe.Slice((*byte)(unsafe.Pointer(addr)), int(length))
	if err := unix.Msync(b, int(flags)); err != nil {
		setDarwinErrno(tls, err)
		return -1
	}
	return 0
}

func pwritev(tls *libc.TLS, fd int32, iov uintptr, iovcnt int32, offset off_t) ssize_t {
	if iovcnt < 0 {
		setDarwinErrno(tls, unix.EINVAL)
		return -1
	}
	var total ssize_t
	curOff := int64(offset)
	vecs := unsafe.Slice((*iovec)(unsafe.Pointer(iov)), int(iovcnt))
	for _, v := range vecs {
		if v.Fiov_len == 0 {
			continue
		}
		buf := unsafe.Slice((*byte)(unsafe.Pointer(v.Fiov_base)), int(v.Fiov_len))
		for len(buf) > 0 {
			n, err := unix.Pwrite(int(fd), buf, curOff)
			if n > 0 {
				total += ssize_t(n)
				curOff += int64(n)
				buf = buf[n:]
			}
			if err != nil {
				if errors.Is(err, unix.EINTR) {
					continue
				}
				if total > 0 {
					return total
				}
				setDarwinErrno(tls, err)
				return -1
			}
			if n == 0 {
				return total
			}
		}
	}
	return total
}

func strcasestr(tls *libc.TLS, hay, needle uintptr) uintptr {
	n := libc.Xstrlen(tls, needle)
	if n == 0 {
		return hay
	}
	for p := hay; *(*byte)(unsafe.Pointer(p)) != 0; p++ {
		if libc.Xstrncasecmp(tls, p, needle, n) == 0 {
			return p
		}
	}
	return 0
}
