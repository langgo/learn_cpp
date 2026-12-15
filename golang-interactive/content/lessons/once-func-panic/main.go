package main

import (
	"fmt"
	"sync"
)

func observe(run func()) {
	defer func() {
		if reason := recover(); reason != nil {
			fmt.Println("panic", reason)
		}
	}()
	run()
	fmt.Println("ok")
}

func main() {
	n := 0
	action := func() {
		n++
		panic("x")
	}
	run := sync.OnceFunc(action)
	observe(run)
	observe(run)
	fmt.Println(n)
}
