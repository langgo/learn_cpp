package main

import (
	"fmt"
)

type A struct{ N int }

func (a *A) Inc() { a.N++ }

func main() {
	m := map[int]A{1: {2}}
	a := m[1]
	a.Inc()
	m[1] = a
	fmt.Println(m[1].N)
}
