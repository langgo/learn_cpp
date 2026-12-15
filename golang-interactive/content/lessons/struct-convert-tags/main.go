package main

import (
	"fmt"
)

type A struct {
	N int `a`
}
type B struct {
	N int `b`
}

func main() {
	a := A{2}
	fmt.Println(B(a).N)
}
