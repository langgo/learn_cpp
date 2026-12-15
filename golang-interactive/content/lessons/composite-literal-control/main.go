package main

import "fmt"

type Size struct{ N int }

func main() {
	size := Size{3}
	if size == (Size{3}) {
		fmt.Println("same")
	}
}
