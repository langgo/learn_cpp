package main

import (
	"fmt"
)

func main() {
	ch := make(chan int, 1)
	ch <- 7
	a := [2]int{}
	select {
	case a[len(ch)] = <-ch:
	}
	fmt.Println(a)
}
