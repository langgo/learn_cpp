package main

import (
	"fmt"
	"slices"
)

func main() {
	items := []string{"a", "b"}
	i := slices.Index(items, "a")
	fmt.Println(i, i >= 0)
}
