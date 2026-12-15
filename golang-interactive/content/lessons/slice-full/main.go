package main

import (
	"fmt"
)

func main() {
	s := make([]int, 4)
	t := s[1:2:3]
	fmt.Println(len(t), cap(t))
}
