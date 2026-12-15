package main

import (
	"fmt"
)

type Point struct{ N int }

func main() {
	a, b := Point{}, Point{}
	fmt.Println(a == b)
}
