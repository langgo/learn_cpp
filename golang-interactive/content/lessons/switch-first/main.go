package main

import (
	"fmt"
)

func main() {
	n := 3
	switch {
	case n > 0:
		fmt.Println("first")
	case n > 2:
		fmt.Println("second")
	default:
		fmt.Println("default")
	}
}
