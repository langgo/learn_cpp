package main

import (
	"fmt"
	"sync"
)

func main() {
	count := 0
	makeValue := func() int {
		count++
		return count
	}
	first := sync.OnceValue(makeValue)
	second := first
	a, b := first(), second()
	c, d := first(), second()
	fmt.Println(a, b, c, d, count)
}
