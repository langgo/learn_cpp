package main

import (
	"fmt"
	"net/url"
)

func main() {
	fields, err := url.ParseQuery("a=&a=x")
	if err != nil {
		panic(err)
	}
	fmt.Printf("%q %t %q\n", fields.Get("a"), fields.Has("a"), fields["a"])
}
