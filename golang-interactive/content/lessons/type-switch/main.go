package main

import (
	"fmt"
)

func main() {
	var x any = 3
	switch v := x.(type) {
	case int:
		fmt.Println(v + 1)
	case string:
		fmt.Println(v + "!")
	default:
		fmt.Println("unknown")
	}
}
