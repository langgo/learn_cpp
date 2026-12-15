package main

import (
	"fmt"
)

func main() {
	a := "\u00e9"
	b := "e\u0301"
	fmt.Println(a == b, b < a)
	fmt.Printf("% x\n% x\n", []byte(a), []byte(b))
}
