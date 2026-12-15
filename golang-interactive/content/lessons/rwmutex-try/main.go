package main

import (
	"fmt"
	"sync"
)

func main() {
	var mu sync.RWMutex
	mu.RLock()
	defer mu.RUnlock()
	ok := mu.TryRLock()
	fmt.Println(ok)
	if ok {
		mu.RUnlock()
	}
}
