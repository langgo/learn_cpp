package main

import "fmt"

func main() {
	n := 0
	valid := n >= 1
	if valid {
		fmt.Println("true 分支")
	} else {
		fmt.Println("false 分支")
	}
}
