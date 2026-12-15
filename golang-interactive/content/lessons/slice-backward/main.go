package main

import (
	"fmt"
	"slices"
)

func main() {
	values := []string{"a", "b", "c"}
	for i, value := range slices.Backward(values) {
		fmt.Println(i, value)
	}
}
