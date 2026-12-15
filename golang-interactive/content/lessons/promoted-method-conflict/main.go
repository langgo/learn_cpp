package main

import (
	"fmt"
)

type A struct{}
type B struct{}

func (A) Value() int { return 1 }
func (B) Value() int { return 2 }

type C struct {
	A
	B
}

func main() {
	c := C{}
	fmt.Println(c.A.Value(), c.B.Value())
}
