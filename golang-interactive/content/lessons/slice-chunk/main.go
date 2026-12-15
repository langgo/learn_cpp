package main

import (
	"fmt"
	"slices"
)

func main() {
	values := []int{1, 2, 3}
	size := 2
	for part := range slices.Chunk(values, size) {
		if len(part) < 1 {
			continue
		}
		fmt.Println(part)
	}
}
