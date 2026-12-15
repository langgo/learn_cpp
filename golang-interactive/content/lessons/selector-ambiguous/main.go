package main

import (
	"fmt"
)

type A struct{ N int }
type B struct{ N int }
type X struct {
	A
	B
}

func main() {
	x := X{A: A{1}, B: B{2}}
	fmt.Println(x.A.N)
}
