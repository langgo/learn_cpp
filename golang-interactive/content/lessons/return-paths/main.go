package main

import (
	"fmt"
)

func value(n int) int {
	if n > 0 {
		return n
	}
	return 0
}

func main() {
	fmt.Println(value(0))
}
