//go:build cgo && !sqlite_omit_load_extension

package multiwriter

/*
#cgo CFLAGS: -DMW_LOADABLE -Dsqlite3_api=mw_cgo_sqlite3_api
*/
import "C"
