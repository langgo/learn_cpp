package main

import (
	"bufio"
	"fmt"
	"strings"
)

func main() {
	r := bufio.NewReader(strings.NewReader("ab"))
	first, _ := r.ReadByte()
	err := r.UnreadByte()
	next, _ := r.ReadByte()
	fmt.Printf("%c %t %c\n", first, err == nil, next)
}
