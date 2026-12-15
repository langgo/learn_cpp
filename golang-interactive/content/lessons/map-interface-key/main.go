package main

import (
	"fmt"
)

func main() {
	m := map[any]string{1: "int", int64(1): "int64", nil: "nil"}
	_, ok := m[uint(1)]
	fmt.Println(m[1], m[int64(1)], m[nil], ok, len(m))
}
