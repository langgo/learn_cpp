package main

import "fmt"

func f() {
	defer func() { fmt.Println(recover()) }()
	panic("x")
}

func main() {
	f()
	fmt.Println("done")
}
