package main

import (
	"fmt"
)

func main() {
	s := []int{1, 2, 3}
	clear(s[1:])
	fmt.Println(s, len(s))
}
