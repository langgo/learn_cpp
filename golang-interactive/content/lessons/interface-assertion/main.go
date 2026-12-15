package main

import (
	"fmt"
)

type Number int

func (a Number) Value() int { return int(a) }
func (a *Number) Set(n int) { *a = Number(n) }

func main() {
	a := Number(2)
	var v interface{ Value() int } = &a
	s, ok := v.(interface{ Set(int) })
	if ok {
		s.Set(5)
	}
	fmt.Println(ok, v.Value())
}
