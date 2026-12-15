package main

import (
	"fmt"
)

func main() {
outer:
	for i := 0; i < 2; i++ {
		for j := 0; j < 2; j++ {
			if j == 0 {
				continue outer
			}
			fmt.Println(i, j)
		}
		if i == 3 {
			continue outer
		}
	}
	fmt.Println("done")
}
