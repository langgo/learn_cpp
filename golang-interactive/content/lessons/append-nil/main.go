package main

import (
	"fmt"
)

func main() {
	var s []int
	s = append(s, 3)
	fmt.Println(s, s == nil)
}
