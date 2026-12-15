package main

import "fmt"

func update(values ...int) {
	values[0]++
}

func main() {
	s := []int{1, 2}
	update(s...)
	fmt.Println(s)
}
