package main

import (
	"fmt"
	"sync/atomic"
)

func main() {
	var slot atomic.Pointer[int]
	fmt.Println(slot.Load() == nil)

	value := new(int)
	*value = 7
	slot.Store(value)
	loaded := slot.Load()
	if loaded == nil {
		fmt.Println("empty")
	} else {
		fmt.Println(*loaded)
	}
}
