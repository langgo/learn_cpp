package main

import (
	"fmt"
)

func main() {
	var n uint8 = 1
	var count uint = 8
	fmt.Printf("%T %d\n", n<<count, n<<count)
}
