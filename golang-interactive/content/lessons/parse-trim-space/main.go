package main

import (
	"fmt"
	"strconv"
	"strings"
)

func main() {
	text := "\u200342 "
	n, err := strconv.Atoi(strings.TrimSpace(text))
	fmt.Println(n, err == nil)
	fmt.Printf("%q\n", strings.TrimSpace(" a b "))
}
