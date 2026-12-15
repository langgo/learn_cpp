package main

import (
	"fmt"
)

func main() {
	s := []int{1, 2}
	t := append(s[:1:1], 9)
	fmt.Println(s, t)
}
