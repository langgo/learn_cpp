package main

import (
	"fmt"
)

type Inner struct{ N int }
type Outer struct{ Inner }

func main() {
	x := Outer{Inner: Inner{3}}
	fmt.Println(x.N, x.Inner.N)
}
