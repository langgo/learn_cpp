package main

import (
	"fmt"
)

type A struct{ N int }
type X struct{ A }

func main() {
	x := X{N: 3}
	fmt.Println(x.N)
}
