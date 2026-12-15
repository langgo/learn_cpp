package main

import (
	"fmt"
	"net/url"
)

func main() {
	base, err := url.Parse("https://example.test/a/b")
	if err != nil {
		panic(err)
	}
	next, err := base.Parse("note")
	if err != nil {
		panic(err)
	}
	fmt.Println(next)
}
