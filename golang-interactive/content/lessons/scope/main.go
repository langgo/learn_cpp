package main

import "fmt"

func main() {
	n := 3
	{
		n := 8
		fmt.Println("内层", n)
	}
	fmt.Println("外层", n)
}
