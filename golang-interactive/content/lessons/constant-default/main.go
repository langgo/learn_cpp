package main

import "fmt"

func main() {
	type int = string
	const x = 1
	v := x
	var s int
	fmt.Printf("%T %T\n", v, s)
}
