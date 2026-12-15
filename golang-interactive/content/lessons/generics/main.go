package main

import "fmt"

func first[T any](items []T) (T, bool) {
	if len(items) == 0 {
		var zero T
		return zero, false
	}
	return items[0], true
}

func main() {
	value, ok := first([]int{250, 300})
	name, found := first([]string{"语", "z"})
	fmt.Printf("%T %v %v\n", value, value, ok)
	fmt.Printf("%T %v %v\n", name, name, found)
}
