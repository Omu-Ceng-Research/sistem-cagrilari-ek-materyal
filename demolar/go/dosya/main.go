package main

import (
	"os"
	"path/filepath"
)

// Atomik dosya değiştirme: geçici dosya → Sync → Rename → klasörü Sync.
func main() {
	klasor := os.Args[1]
	f, err := os.CreateTemp(klasor, "harita-*.tmp")
	if err != nil {
		panic(err)
	}
	f.WriteString("shard-0: dugum-1,dugum-2\n")
	if err := f.Sync(); err != nil {
		panic(err)
	}
	f.Close()
	if err := os.Rename(f.Name(), filepath.Join(klasor, "harita.txt")); err != nil {
		panic(err)
	}
	d, _ := os.Open(klasor)
	d.Sync()
	d.Close()
}
