package main

import (
	"bytes"
	"fmt"
)

func main() {
	var b bytes.Buffer
	b.WriteString("abc")
	s := b.String()
	v := b.Bytes()
	v[0] = 'X'
	fmt.Println(s, b.String(), b.Len())
}
