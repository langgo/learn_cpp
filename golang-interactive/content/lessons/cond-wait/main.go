package main

import (
	"fmt"
	"sync"
)

func main() {
	var mu sync.Mutex
	c := sync.NewCond(&mu)
	ready, n := false, 0
	mu.Lock()
	go func() {
		mu.Lock()
		ready = true
		c.Signal()
		n = 8
		mu.Unlock()
	}()
	for !ready {
		c.Wait()
	}
	fmt.Println(n)
	mu.Unlock()
}
