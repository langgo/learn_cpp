package main

import (
	"fmt"
)

type Inner struct{ N int }
type Outer struct {
	Inner
	N int
}

func main() {
	x := Outer{Inner: Inner{2}, N: 3}
	fmt.Println(x.N, x.Inner.N)
}
