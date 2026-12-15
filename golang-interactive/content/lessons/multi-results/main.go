package main

import (
	"fmt"
)

func pair(n int) (int, int) { return n, n * 2 }

func main() {
	a, b := pair(3)
	fmt.Println(a, b)
}
