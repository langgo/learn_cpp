package main

import (
	"fmt"
	"iter"
)

func seq(yield func(int) bool) {
	defer fmt.Println("end")
	if !yield(1) {
		return
	}
	yield(2)
}

func main() {
	next, stop := iter.Pull(seq)
	fmt.Println(next())
	stop()
	fmt.Println(next())
}
