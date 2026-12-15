package main

import (
	"fmt"
)

func main() {
	s := "\xff"
	for i, r := range s {
		fmt.Printf("%d %U\n", i, r)
	}
}
