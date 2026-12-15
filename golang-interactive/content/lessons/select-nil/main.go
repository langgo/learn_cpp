package main

import (
	"fmt"
)

func main() {
	var ch chan int
	ch = make(chan int)
	close(ch)
	select {
	case _, ok := <-ch:
		fmt.Println(ok)
	default:
		fmt.Println("waiting")
	}
}
