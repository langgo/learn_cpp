package main

import (
	"fmt"
)

func f(ch chan<- int) { ch <- 2 }

func main() {
	ch := make(chan int, 1)
	f(ch)
	fmt.Println(<-ch)
}
