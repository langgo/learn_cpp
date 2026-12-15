package main

import (
	"fmt"
)

func main() {
	var x any = 2
	n, ok := x.(int)
	fmt.Println(n, ok)
}
