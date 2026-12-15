package main

import (
	"fmt"
)

func count(ns ...int) int { return len(ns) }

func main() {
	fmt.Println(count(1, 2))
}
