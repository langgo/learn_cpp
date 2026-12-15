package main

import (
	"fmt"
)

func main() {
	var m map[string]int
	m = make(map[string]int)
	m["a"]++
	fmt.Println(m["a"])
}
