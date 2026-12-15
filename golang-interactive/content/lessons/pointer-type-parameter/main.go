package main

import (
	"fmt"
)

type Cell int

func (c *Cell) Set(n int)               { *c = Cell(n) }
func set[T interface{ Set(int) }](p *T) { (*p).Set(7) }

func main() {
	x := Cell(1)
	p := &x
	set(&p)
	fmt.Println(x)
}
