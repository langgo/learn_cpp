package main

import (
	"fmt"
	"sync"
	"sync/atomic"
)

func main() {
	var group sync.WaitGroup
	var n atomic.Int64
	for range 2 {
		group.Go(func() { n.Add(1) })
	}
	group.Wait()
	fmt.Println(n.Load())
}
