package main

import (
	"fmt"
)

func count[T any](values []T) int { return len(values) }

func main() {
	fmt.Println(count([]string(nil)))
	fmt.Println(count[string](nil))
}
