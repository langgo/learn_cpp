package main

import (
	"fmt"
)

func seq(yield func(int) bool) {
	for i := 0; i < 3; i++ {
		if !yield(i) {
			fmt.Println("stop")
			return
		}
	}
}

func main() {
	for n := range seq {
		fmt.Println(n)
		if n == 1 {
			break
		}
	}
}
