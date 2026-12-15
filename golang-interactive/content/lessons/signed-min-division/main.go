package main

import (
	"fmt"
)

func main() {
	n, d := int8(-128), int8(-1)
	fmt.Println(n/d, n%d)
}
