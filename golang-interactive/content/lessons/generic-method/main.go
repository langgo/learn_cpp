package main

import (
	"fmt"
)

type X struct{}

func (X) Echo[T any](x T) T { return x }

func main() {
	fmt.Printf("%T\n", X{}.Echo(2))
}
