package main

import (
	"fmt"
	"strings"
)

func main() {
	head, tail, found := strings.Cut("x=", "=")
	fmt.Printf("%q %q %t\n", head, tail, found)
}
