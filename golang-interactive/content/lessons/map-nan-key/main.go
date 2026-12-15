package main

import (
	"fmt"
	"math"
)

func main() {
	k := math.NaN()
	m := map[float64]int{}
	m[k] = 1
	m[k] = 2
	v, ok := m[k]
	fmt.Println(k == k, v, ok, len(m))
	delete(m, k)
	fmt.Println(len(m))
	clear(m)
	fmt.Println(len(m))
}
