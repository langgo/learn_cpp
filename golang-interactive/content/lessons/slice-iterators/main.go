package main

import (
	"fmt"
	"slices"
)

func main() {
	ns := []int{4, 9}
	for item := range slices.Values(ns) {
		fmt.Println(item)
	}
}
