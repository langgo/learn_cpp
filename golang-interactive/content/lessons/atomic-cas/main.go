package main

import (
	"fmt"
	"sync/atomic"
)

func main() {
	var n atomic.Int32
	n.Store(4)
	ok := n.CompareAndSwap(3, 6)
	old := n.Swap(9)
	fmt.Println(ok, old, n.Load())
}
