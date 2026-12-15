package main

import (
	"fmt"
)

func main() {
	s := "ab"
	b := []byte(s)
	b[0] = 'c'
	fmt.Println(s, string(b))
}
