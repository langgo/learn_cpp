package main

import (
	"cmp"
	"fmt"
	"slices"
)

func main() {
	s := []string{"bb", "a", "aa", "b"}
	slices.SortStableFunc(s, func(x, y string) int { return cmp.Compare(len(x), len(y)) })
	fmt.Println(s)
}
