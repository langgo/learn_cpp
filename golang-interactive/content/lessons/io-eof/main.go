package main

import (
	"fmt"
	"io"
	"strings"
)

func main() {
	r := strings.NewReader("")
	var b [1]byte
	n, err := r.Read(b[:])
	fmt.Println(n, err == io.EOF)
}
