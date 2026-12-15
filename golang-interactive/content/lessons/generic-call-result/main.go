package main

import (
	"fmt"
)

func convert[To, From ~int | ~int64](n From) To { return To(n) }

func main() {
	var n int = 3
	var result int64 = convert[int64](n)
	fmt.Printf("%T %d\n", result, result)
}
