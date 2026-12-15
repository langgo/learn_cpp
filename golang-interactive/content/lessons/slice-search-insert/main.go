package main

import (
	"fmt"
	"slices"
)

func main() {
	ns := []int{1, 3, 3, 7}
	x := 5
	i, ok := slices.BinarySearch(ns, x)
	if !ok {
		ns = slices.Insert(ns, i, x)
	}
	fmt.Println(i, ok, ns)
}
