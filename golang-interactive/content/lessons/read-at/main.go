package main

import (
	"fmt"
	"io"
	"strings"
)

func main() {
	r := strings.NewReader("abcd")
	buf := make([]byte, 3)
	n, err := r.ReadAt(buf, 2)
	fmt.Printf("%q %t\n", buf[:n], err == io.EOF)
	b, _ := r.ReadByte()
	fmt.Printf("%c\n", b)
}
