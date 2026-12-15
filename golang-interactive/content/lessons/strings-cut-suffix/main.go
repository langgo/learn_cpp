package main

import (
	"fmt"
	"strings"
)

func main() {
	s := "xaba"
	suffix := "ab"
	head, ok := strings.CutSuffix(s, suffix)
	fmt.Printf("%q %t\n", head, ok)
	fmt.Printf("%q\n", strings.TrimRight(s, suffix))
}
