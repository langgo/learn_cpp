package main

import (
	"fmt"
	"strings"
)

func main() {
	scan := fmt.Fscanln
	for _, input := range []string{"1\n2", "1 2", "1 2\n"} {
		var a, b int
		n, err := scan(strings.NewReader(input), &a, &b)
		fmt.Println(n, a, b, err != nil)
	}
}
