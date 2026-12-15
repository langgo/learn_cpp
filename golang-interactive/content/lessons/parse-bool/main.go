package main

import (
	"fmt"
	"strconv"
	"strings"
)

func main() {
	text := "TrUe"
	v, err := strconv.ParseBool(text)
	fmt.Println(v, err == nil)
	fmt.Println(strings.ToLower(text))
}
