package main

import (
	"fmt"
	"strings"
)

func main() {
	out := strings.Map(func(r rune) rune {
		if r == 'a' {
			return -1
		}
		return r
	}, "aba")
	fmt.Printf("%d %q\n", len(out), out)
}
