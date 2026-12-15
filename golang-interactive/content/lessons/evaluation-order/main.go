package main

import (
	"fmt"
)

func main() {
	f := func(n int) int { fmt.Print(n); return n }
	_ = f(1) + f(2)
	fmt.Println()
}
