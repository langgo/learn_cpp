package main

import (
	"fmt"
)

func value() (out int) { out = 2; return }

func main() {
	fmt.Println(value())
}
