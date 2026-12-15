package main

import (
	"fmt"
)

func main() {
	a := [2]int{1, 2}
	s := a[:]
	s[0] = 9
	fmt.Println(a, s)
}
