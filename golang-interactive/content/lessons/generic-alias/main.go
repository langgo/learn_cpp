package main

import (
	"fmt"
)

type List[T any] = []T

func main() {
	var s List[int]
	fmt.Printf("%T\n", s)
}
