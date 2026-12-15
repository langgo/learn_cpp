package main

import (
	"fmt"
	"strings"
)

func main() {
	s := "  a\tb  "
	parts := strings.Fields(s)
	fmt.Printf("%d %q\n", len(parts), parts)
}
