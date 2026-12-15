package main

import (
	"bytes"
	"fmt"
)

func main() {
	var out bytes.Buffer
	fmt.Fprint(&out, "x", 1, 2)
	fmt.Printf("%q\n", out.String())
}
