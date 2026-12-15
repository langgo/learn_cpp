package main

import (
	"fmt"
)

func main() {
	x := []int{1, 2}
	i := 0
	i, x[i] = 1, 9
	fmt.Println(i, x)
}
