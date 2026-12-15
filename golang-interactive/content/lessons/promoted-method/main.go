package main

import (
	"fmt"
)

type A struct{ N int }

func (a A) Value() int { return a.N }

type X struct{ A }

func main() {
	x := X{A: A{3}}
	fmt.Println(x.Value())
}
