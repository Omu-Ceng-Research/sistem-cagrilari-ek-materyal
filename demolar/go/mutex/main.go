package main

import (
	"fmt"
	"os"
	"sync"
)

func main() {
	var mu sync.Mutex
	n := 0
	g := 1
	if os.Args[1] == "cekisme" {
		g = 8
	}
	var wg sync.WaitGroup
	for i := 0; i < g; i++ {
		wg.Add(1)
		go func() {
			defer wg.Done()
			for j := 0; j < 1000000/g; j++ {
				mu.Lock()
				n++
				mu.Unlock()
			}
		}()
	}
	wg.Wait()
	fmt.Println(n)
}
