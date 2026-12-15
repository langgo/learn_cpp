package main

import (
	"fmt"
	"strings"
)

func main() {
	reader := strings.NewReader("abcd")
	buffer := make([]byte, 2)
	n, _ := reader.Read(buffer)
	fmt.Printf("%q %d %d\n", buffer[:n], reader.Len(), reader.Size())
}
