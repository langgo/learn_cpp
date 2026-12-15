package main

import (
	"fmt"
	"strings"
)

func main() {
	for line := range strings.Lines("a\nb") {
		fmt.Printf("%q\n", line)
	}
}
