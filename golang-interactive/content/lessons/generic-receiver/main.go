package main

import (
	"fmt"
)

type Box[T any] struct{ V T }

func (b Box[T]) Value() T { return b.V }

func main() {
	b := Box[int]{2}
	fmt.Println(b.Value())
}
