package main

import (
	"fmt"
)

func main() {
	b := append([]byte{'a'}, "bc"...)
	fmt.Println(string(b))
}
