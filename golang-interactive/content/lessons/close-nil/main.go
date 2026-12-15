package main

import (
	"fmt"
)

func main() {
	var ch chan int
	ch = make(chan int)
	close(ch)
	fmt.Println("closed")
}
