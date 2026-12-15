package main

import (
	"fmt"
	"maps"
)

func main() {
	a := map[string][]int{"x": {1}}
	b := maps.Clone(a)
	target := b
	target["x"][0] = 2
	target["y"] = []int{3}
	fmt.Println(len(a), len(b), a["x"][0])
}
