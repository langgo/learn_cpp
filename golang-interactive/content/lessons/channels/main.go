package main

import "fmt"

func calculate(result chan<- int, n int) {
	result <- n * 250
}

func main() {
	result := make(chan int)
	go calculate(result, 3)
	fmt.Println(<-result)
}
