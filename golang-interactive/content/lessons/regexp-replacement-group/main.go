package main

import (
	"fmt"
	"regexp"
)

func main() {
	r := regexp.MustCompile("([0-9]+)")
	text := "a12 b3"
	fmt.Println(r.ReplaceAllString(text, "$1x"))
	fmt.Println(r.ReplaceAllLiteralString(text, "$1x"))
}
