package main

import "fmt"

func main() {
	values := []int{100, 250, 300}
	selected := values[1:3]
	selected[0] = 900
	fmt.Println(values)
}
