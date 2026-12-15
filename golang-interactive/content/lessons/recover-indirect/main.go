package main

import (
	"fmt"
)

func helper() any { return recover() }

func main() {
	defer func() { fmt.Println(recover()) }()
	panic("x")
}
