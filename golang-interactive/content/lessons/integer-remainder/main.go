package main

import (
	"fmt"
)

func main() {
	n := -8
	q, r := n/3, n%3
	i := r
	if i < 0 {
		i += 3
	}
	fmt.Println(q, r, i)
}
