package main

import (
	"fmt"
	"io"
	"strings"
)

func main() {
	r := strings.NewReader("ab")
	buf := make([]byte, 3)
	n, err := io.ReadFull(r, buf)
	fmt.Printf("%d %q %t %t\n", n, buf[:n], err == io.EOF, err == io.ErrUnexpectedEOF)
}
