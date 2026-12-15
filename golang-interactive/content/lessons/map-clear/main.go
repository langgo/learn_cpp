package main

import (
	"fmt"
)

func main() {
	m := map[string]int{"a": 1, "b": 2}
	n := m
	clear(m)
	fmt.Println(len(n))
}
