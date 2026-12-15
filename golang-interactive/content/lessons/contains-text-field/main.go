package main

import (
	"fmt"
	"slices"
	"strings"
)

func main() {
	text := "dogfish\tbird"
	fmt.Println(strings.Contains(text, "dog"))
	fmt.Println(slices.Contains(strings.Fields(text), "dog"))
}
