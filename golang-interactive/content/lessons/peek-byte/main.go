package main

import (
	"bufio"
	"fmt"
	"strings"
)

func main() {
	r := bufio.NewReader(strings.NewReader("abc"))
	b, _ := r.Peek(2)
	fmt.Println(string(b))
	n, _ := r.ReadByte()
	fmt.Printf("%c\n", n)
}
