package main

import (
	"bufio"
	"fmt"
	"strings"
)

func main() {
	reader := bufio.NewReader(strings.NewReader("abcdef"))
	n, discardErr := reader.Discard(2)
	text, readErr := reader.ReadString('e')
	fmt.Printf("%d %v %q %v\n", n, discardErr, text, readErr)
}
