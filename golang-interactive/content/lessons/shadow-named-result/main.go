package main

import (
	"fmt"
)

func value() (out int) {
	if true {
		out = 2
		return
	}
	return
}

func main() {
	fmt.Println(value())
}
