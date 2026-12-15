package main

import (
	"fmt"
)

func size() (n int, err error) { return 3, nil }

func main() {
	n, err := size()
	fmt.Println(n, err == nil)
}
