package main

import (
	"fmt"
)

func publish(out chan<- int, n int) { out <- n }

func main() {
	value := 2
	out := make(chan int)
	go publish(out, value)
	value = 9
	fmt.Println(<-out, value)
}
