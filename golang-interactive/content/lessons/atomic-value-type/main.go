package main

import (
	"fmt"
	"sync/atomic"
)

func store(v *atomic.Value, x any) {
	defer func() { fmt.Println("panic", recover() != nil) }()
	v.Store(x)
}

func main() {
	var v atomic.Value
	v.Store(1)
	store(&v, 2)
	fmt.Println(v.Load())
}
