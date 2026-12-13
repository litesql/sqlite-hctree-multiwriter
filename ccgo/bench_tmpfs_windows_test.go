//go:build windows && (amd64 || arm64)

package multiwriter_test

func isTmpfs(_ string) bool {
	return false
}
