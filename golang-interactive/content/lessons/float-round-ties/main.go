package main

import (
	"fmt"
	"math"
)

func main() {
	round := math.Round
	for _, n := range []float64{2.5, 3.5, -2.5} {
		fmt.Println(round(n))
	}
}
