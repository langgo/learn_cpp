package main

import (
	"fmt"
)

func counter() func() int { n := 0; return func() int { n++; return n } }

func main() {
	first := counter()
	alias := first
	other := counter()
	fmt.Println(first(), alias(), other())
}
