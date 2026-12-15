package main

import (
	"fmt"
	"math"
)

func main() {
	v := math.NaN()
	fmt.Println(v == v, v < 0, v >= 0)
}
