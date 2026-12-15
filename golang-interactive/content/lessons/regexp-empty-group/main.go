package main

import (
	"fmt"
	"regexp"
)

func main() {
	r := regexp.MustCompile("^(a*)(b)?$")
	text := ""
	values := r.FindStringSubmatch(text)
	indices := r.FindStringSubmatchIndex(text)
	for i := 1; i < len(values); i++ {
		fmt.Printf("%q %t\n", values[i], indices[2*i] >= 0)
	}
}
