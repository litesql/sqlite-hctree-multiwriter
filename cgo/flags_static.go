//go:build cgo && sqlite_omit_load_extension

package multiwriter

/*
#cgo CFLAGS: -DSQLITE_CORE
*/
import "C"
