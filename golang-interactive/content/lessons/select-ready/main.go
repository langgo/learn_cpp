package main

import (
	"fmt"
)

func main() {
	a, b := make(chan int, 1), make(chan int, 1)
	a <- 1
	b <- 2
	v := 0
	select {
	case v = <-a:
	case v = <-b:
	}
	fmt.Println(v == 1 || v == 2)
}
