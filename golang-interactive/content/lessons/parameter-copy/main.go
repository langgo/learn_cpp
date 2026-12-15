package main

import (
	"fmt"
)

func change(n int) int { n = 9; return n }

func main() {
	n := 2
	fmt.Println(change(n), n)
}
