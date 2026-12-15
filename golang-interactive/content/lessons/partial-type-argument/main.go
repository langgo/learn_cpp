package main

import (
	"fmt"
)

func pair[A, B any](a A, b B) (A, B) { return a, b }

func main() {
	a, b := pair[int](1, "x")
	fmt.Printf("%T %T\n", a, b)
}
