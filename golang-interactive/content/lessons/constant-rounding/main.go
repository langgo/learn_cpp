package main

import (
	"fmt"
)

func main() {
	const a, b = 0.1, 0.2
	x, y := a, b
	fmt.Println(a+b == 0.3)
	fmt.Println(x+y == 0.3)
}
