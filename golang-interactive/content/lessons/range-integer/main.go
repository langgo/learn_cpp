package main

import "fmt"

func main() {
	n := 3
	for i := range n {
		fmt.Println(i)
		n = 1
	}
	fmt.Println("n", n)

	var j uint8
	for j = range 2 {
		fmt.Printf("%T %d\n", j, j)
	}
}
