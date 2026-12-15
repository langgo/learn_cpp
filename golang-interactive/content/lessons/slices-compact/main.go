package main

import (
	"fmt"
	"slices"
)

func main() {
	s := []string{"a", "b", "a", "a"}
	s = slices.Compact(s)
	fmt.Println(s)
}
