package main

import (
	"bufio"
	"bytes"
	"fmt"
)

func main() {
	var b bytes.Buffer
	w := bufio.NewWriterSize(&b, 8)
	n, err := w.WriteString("ab")
	if err != nil {
		panic(err)
	}
	fmt.Println(n, b.Len())
	if err := w.Flush(); err != nil {
		panic(err)
	}
	fmt.Println(b.Len())
}
