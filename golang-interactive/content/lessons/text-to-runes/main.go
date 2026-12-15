package main

import (
	"fmt"
)

func main() {
	s := "Go语"
	r := []rune(s)
	fmt.Println(len(s), len(r))
}
