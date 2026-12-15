package main

import (
	"fmt"
	"iter"
	"slices"
)

func seq() iter.Seq[int] {
	n := 1
	return func(yield func(int) bool) {
		for n <= 2 {
			v := n
			n++
			if !yield(v) {
				return
			}
		}
	}
}

func main() {
	s := seq()
	fmt.Println(slices.Collect(s))
	fmt.Println(slices.Collect(s) == nil)
}
