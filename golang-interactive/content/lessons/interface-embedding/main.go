package main

import (
	"fmt"
)

type A interface{ Text() string }
type B interface{ Text() string }
type AB interface {
	A
	B
}
type Word string

func (w Word) Text() string { return string(w) }

func main() {
	var v AB = Word("go")
	fmt.Println(v.Text())
}
