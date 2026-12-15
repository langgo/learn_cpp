package main

import (
	"fmt"
)

func main() {
	var n int8 = -3
	fmt.Println(n/2, n>>1, uint8(n)>>1)
}
