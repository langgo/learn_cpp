package main

import (
	"fmt"
)

func id[T any](v T) T { return v }

func main() {
	f := (func(int) int)(id)
	fmt.Println(f(2))
}
