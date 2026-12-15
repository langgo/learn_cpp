package main

import (
	"fmt"
)

func main() {
	var a any = 1
	b := a
	fmt.Println(a == b)
}
