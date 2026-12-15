package main

import (
	"fmt"
	"sync"
)

func main() {
	var mu sync.Mutex
	var group sync.WaitGroup
	n := 0
	for range 3 {
		group.Go(func() { mu.Lock(); n++; mu.Unlock() })
	}
	group.Wait()
	fmt.Println(n)
}
