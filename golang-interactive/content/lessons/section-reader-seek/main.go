package main

import (
	"fmt"
	"io"
	"strings"
)

func main() {
	r := io.NewSectionReader(strings.NewReader("abcdef"), 2, 3)
	pos, err := r.Seek(1, io.SeekStart)
	if err != nil {
		panic(err)
	}
	rest, err := io.ReadAll(r)
	if err != nil {
		panic(err)
	}
	fmt.Printf("%d %q\n", pos, rest)
}
