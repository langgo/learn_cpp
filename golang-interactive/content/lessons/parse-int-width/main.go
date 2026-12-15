package main

import (
	"fmt"
	"strconv"
)

func main() {
	n, err := strconv.ParseInt("12", 10, 8)
	fmt.Printf("%T %d %t\n", n, n, err != nil)
}
