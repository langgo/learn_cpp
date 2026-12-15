package main

import (
	"fmt"
)

type Step func(int) int

func (s Step) Apply(n int) int { return s(n) }

func main() {
	inc := func(n int) int { return n + 1 }
	f := Step(inc)
	var a interface{ Apply(int) int } = f
	fmt.Println(f(2), a.Apply(3))
}
