package main

import (
	"fmt"
	"strings"
)

func main() {
	var text strings.Builder
	text.WriteString("ab")
	text.Reset()
	text.WriteString("cd")
	fmt.Println(text.Len(), text.String())
}
