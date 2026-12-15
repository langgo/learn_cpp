package main

import (
	"fmt"
)

type Index int

func main() {
	var n Index = 2
	fmt.Printf("%T %d\n", n, n)
}
