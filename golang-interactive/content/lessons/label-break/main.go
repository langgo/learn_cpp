package main

import (
	"fmt"
)

func main() {
outer:
	for i := 0; i < 2; i++ {
		for j := 0; j < 2; j++ {
			if j == 1 && i == 0 {
				break outer
			}
			fmt.Println(i, j)
		}
		if i == 3 {
			break outer
		}
	}
}
