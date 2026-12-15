package main

import (
	"fmt"
	"slices"
)

func main() {
	s := []int{3, 8}
	fmt.Println(slices.Repeat(s, 2))
}
