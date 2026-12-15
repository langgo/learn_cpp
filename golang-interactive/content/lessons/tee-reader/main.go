package main

import (
	"bytes"
	"fmt"
	"io"
	"strings"
)

func main() {
	var dst bytes.Buffer
	r := io.TeeReader(strings.NewReader("abc"), &dst)
	fmt.Printf("%q\n", dst.String())
	first := make([]byte, 1)
	_, _ = io.ReadFull(r, first)
	fmt.Printf("%q\n", dst.String())
	_, _ = io.ReadAll(r)
	fmt.Printf("%q\n", dst.String())
}
