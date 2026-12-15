package main

import (
	"fmt"
)

func main() {
	p := new(42)
	fmt.Printf("%T %d\n", p, *p)
}
