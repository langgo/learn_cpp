package main

import (
	"fmt"
)

func main() {
	var p *int
	n := 3
	_ = n
	p = &n
	fmt.Println(*p)
}
