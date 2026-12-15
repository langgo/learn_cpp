package main

import (
	"fmt"
)

func main() {
	var s []int
	s = []int{}
	fmt.Println(len(s), s == nil)
}
