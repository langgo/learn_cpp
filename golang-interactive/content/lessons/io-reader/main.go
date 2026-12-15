package main

import (
	"fmt"
	"strings"
)

func main() {
	r := strings.NewReader("abc")
	buf := make([]byte, 2)
	n, err := r.Read(buf)
	fmt.Printf("%d %q %v\n", n, buf[:n], err)
}
