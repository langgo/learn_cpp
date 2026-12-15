package main

import (
	"bufio"
	"fmt"
	"io"
	"strings"
)

func main() {
	r := bufio.NewReader(strings.NewReader("ab"))
	s, err := r.ReadString('\n')
	fmt.Printf("%q %t\n", s, err == io.EOF)
}
