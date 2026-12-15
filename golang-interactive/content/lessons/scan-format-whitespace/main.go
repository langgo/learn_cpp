package main

import (
	"fmt"
	"strings"
)

func main() {
	input := " 中 a"
	var first rune
	var second string
	n, err := fmt.Fscanf(strings.NewReader(input), "%c%s", &first, &second)
	fmt.Printf("%d %q %q %v\n", n, first, second, err)
}
