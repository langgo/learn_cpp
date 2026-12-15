package main

import (
	"fmt"
)

func main() {
	i := 0
	next := func() int { old := i; i++; return old }
	s := []int{3, 4}
	s[next()] += 2
	fmt.Println(i, s)
}
