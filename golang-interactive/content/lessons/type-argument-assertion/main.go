package main

import (
	"fmt"
)

func asInt[T any](value T) (int, bool) {
	n, ok := any(value).(int)
	return n, ok
}

func main() {
	fmt.Println(asInt(9))
	fmt.Println(asInt("9"))
}
