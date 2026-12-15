package main

import (
	"fmt"
)

func main() {
	var f []func() int
	for _, n := range []int{1, 2} {
		f = append(f, func() int { return n })
	}
	fmt.Println(f[0](), f[1]())
}
