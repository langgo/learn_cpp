package main

import (
	"fmt"
	"slices"
)

func main() {
	left := []int{1, 9}
	right := []int{1, 3, 7}
	fmt.Println(slices.Compare(left, right))
}
