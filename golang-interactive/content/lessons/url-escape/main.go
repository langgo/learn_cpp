package main

import (
	"fmt"
	"net/url"
)

func main() {
	text := "a+b c/d"
	query := url.QueryEscape(text)
	segment := url.PathEscape(text)
	decode := url.QueryUnescape
	for _, s := range []string{query, segment} {
		value, err := decode(s)
		fmt.Printf("%s %q %t\n", s, value, err == nil)
	}
}
