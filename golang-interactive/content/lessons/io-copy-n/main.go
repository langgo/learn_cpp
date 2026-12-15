package main

import (
	"bytes"
	"fmt"
	"io"
	"strings"
)

func main() {
	var out bytes.Buffer
	r := strings.NewReader("ab")
	n, err := io.CopyN(&out, r, 2)
	fmt.Printf("%d %q %t\n", n, out.String(), err == io.EOF)
}
