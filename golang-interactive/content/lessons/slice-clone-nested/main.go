package main

import (
	"fmt"
	"slices"
)

func main() {
	a := [][]int{{1, 2}}
	b := slices.Clone(a)
	inner := b[0]
	inner[0] = 9
	fmt.Println(a, inner)
	b[0] = []int{8}
	fmt.Println(a, b)
}
