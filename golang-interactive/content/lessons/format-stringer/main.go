package main

import (
	"fmt"
)

type Text string

func (t Text) String() string { return "<" + string(t) + ">" }

func main() {
	t := Text("x")
	fmt.Printf("%s\n", t)
}
