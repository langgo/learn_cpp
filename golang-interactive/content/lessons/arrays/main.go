package main

import "fmt"

func main() {
	source := [2]int{100, 250}
	copy := source
	copy[0] = 300
	fmt.Println(source, copy)
}
