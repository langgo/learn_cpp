package main

import (
	"fmt"
)

func main() {
	var f func(int) int = func(n int) int { return n * 2 }
	fmt.Println(f(3))
}
