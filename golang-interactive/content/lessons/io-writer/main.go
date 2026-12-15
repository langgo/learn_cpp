package main

import (
	"bytes"
	"fmt"
)

func main() {
	var b bytes.Buffer
	n, err := fmt.Fprint(&b, "ab")
	fmt.Println(n, err, b.String())
}
