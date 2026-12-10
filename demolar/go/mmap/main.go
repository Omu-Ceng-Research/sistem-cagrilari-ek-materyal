package main

import (
	"fmt"
	"os"
	"syscall"
	"unsafe"
)

// vektor.dat benzeri dosyayı eşleyip []float32 olarak okur; GC bu belleği taramaz.
func main() {
	f, _ := os.Open(os.Args[1])
	st, _ := f.Stat()
	b, err := syscall.Mmap(int(f.Fd()), 0, int(st.Size()), syscall.PROT_READ, syscall.MAP_SHARED)
	if err != nil {
		panic(err)
	}
	f.Close()
	v := unsafe.Slice((*float32)(unsafe.Pointer(&b[0])), len(b)/4)
	var t float32
	for _, x := range v {
		t += x
	}
	fmt.Println(len(v), t)
	syscall.Munmap(b)
}
