package main

import (
	"fmt"
	"sync"
)

func main() {
	var m sync.Map
	first, found := m.LoadOrStore("x", 1)
	fmt.Println(first, found)
	next, found := m.LoadOrStore("x", 2)
	fmt.Println(next, found)
	value, _ := m.Load("x")
	fmt.Println(value)
}
