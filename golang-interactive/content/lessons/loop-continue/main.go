package main

import (
	"fmt"
)

func main() {
	for i := 0; i < 4; i++ {
		if i == 2 {
			continue
		}
		fmt.Print(i)
	}
	fmt.Println()
}
