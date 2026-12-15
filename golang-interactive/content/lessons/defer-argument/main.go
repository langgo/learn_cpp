package main

import (
	"fmt"
)

func main() {
	n := 1
	defer fmt.Println(n)
	n = 2
}
