package main

import "fmt"

type A int

func (a A) Add(n int) int { return int(a) + n }

func main() {
	f := A.Add
	fmt.Printf("%T %d\n", f, f(A(2), 3))

	a := A(2)
	g := (*A).Add
	fmt.Printf("%T %d\n", g, g(&a, 3))
}
