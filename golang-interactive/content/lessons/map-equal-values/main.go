package main

import (
	"fmt"
	"maps"
	"slices"
)

func sameLength(a, b []int) bool { return len(a) == len(b) }
func sameValues(a, b []int) bool { return slices.Equal(a, b) }

func main() {
	a := map[string][]int{"x": {1, 2}}
	b := map[string][]int{"x": {1, 3}}
	fmt.Println(maps.EqualFunc(a, b, sameLength))
}
