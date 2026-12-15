package main

import (
	"fmt"
)

var a = b + 1
var b = 4

func init() { fmt.Println(a, b); b = 9 }

func main() {
	fmt.Println(a, b)
}
