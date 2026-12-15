package main

import (
	"fmt"
	"io"
	"strings"
)

func main() {
	r := strings.NewReader("abcde")
	prefix, _ := io.ReadAll(io.LimitReader(r, 2))
	rest, _ := io.ReadAll(r)
	fmt.Printf("%q %q\n", prefix, rest)
}
