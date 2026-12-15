package main

import (
	"fmt"
)

type A struct{ N int }

func (a A) Value() int { return a.N }

func main() {
	a := A{2}
	f := a.Value
	a.N = 9
	fmt.Println(f(), a.Value())
}
