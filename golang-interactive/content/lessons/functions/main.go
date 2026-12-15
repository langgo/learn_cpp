package main

import "fmt"

func multiply(n, factor int) int {
	return n * factor
}

func main() {
	fmt.Println(multiply(3, 250))
	fmt.Println(multiply(2, 120))
}
