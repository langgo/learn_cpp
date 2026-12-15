package main

import (
	"fmt"
)

func main() {
	n := 0
again:
	n++
	if n < 2 {
		goto again
	}
	fmt.Println(n)
}
