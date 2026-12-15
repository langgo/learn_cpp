package main

import (
	"fmt"
)

type Word string

func main() {
	words := []Word{"hi", "go"}
	out := make([]string, len(words))
	for i, w := range words {
		out[i] = string(w)
	}
	fmt.Printf("%q\n", out)
}
