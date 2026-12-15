package main

import (
	"fmt"
)

func main() {
	s := "Go语"
	fmt.Printf("%T %q\n", s[0], s[:2])
}
