package main

import "fmt"

func main() {
	values := make(chan int, 2)
	values <- 0
	values <- 250
	close(values)
	for value := range values {
		fmt.Println("收到", value)
	}
	value, ok := <-values
	fmt.Println(value, ok)
}
