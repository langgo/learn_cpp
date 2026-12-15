package main

import (
	"fmt"
)

type Box[T any] struct{ Value T }

func main() {
	b := Box[int]{Value: 1}
	fmt.Printf("%T\n", b.Value)
}
