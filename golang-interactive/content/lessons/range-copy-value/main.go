package main

import (
	"fmt"
)

func main() {
	s := []int{1, 2}
	for i, v := range s {
		v++
		_ = i
		_ = v
	}
	fmt.Println(s)
}
