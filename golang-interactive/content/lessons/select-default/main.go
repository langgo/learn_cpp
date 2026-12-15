package main

import (
	"fmt"
)

func main() {
	ch := make(chan int, 1)
	ch <- 2
	select {
	case n := <-ch:
		fmt.Println(n)
	default:
		fmt.Println("empty")
	}
}
