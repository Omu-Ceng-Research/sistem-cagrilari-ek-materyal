package main

import (
	"io"
	"net"
	"os"
)

// mod: dosya (dosya→dosya) | tcp (dosya→soket)
func main() {
	g, _ := os.Open(os.Args[2])
	defer g.Close()
	if os.Args[1] == "dosya" {
		h, _ := os.Create(os.Args[3])
		io.Copy(h, g)
		h.Close()
		return
	}
	ln, _ := net.Listen("tcp", "127.0.0.1:0")
	bitti := make(chan struct{})
	go func() {
		c, _ := ln.Accept()
		io.Copy(io.Discard, c)
		close(bitti)
	}()
	c, _ := net.Dial("tcp", ln.Addr().String())
	io.Copy(c, g)
	c.Close()
	<-bitti
}
