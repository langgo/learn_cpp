package main

import (
	"fmt"
)

type I interface{ Size() int }
type A int
type B int

func (a A) Size() int { return int(a) }
func (b B) Size() int { return int(b) * 2 }

func main() {
	var x I = A(3)
	fmt.Println(x.Size())
}
