package main

import (
	"fmt"
)

func main() {
	n := -1
	switch {
	case n < 0:
		fmt.Println("negative")
	default:
		fmt.Println("other")
	}
}
