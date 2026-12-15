package main

import "fmt"

func main() {
	status := "a"
	switch status {
	case "a":
		fmt.Println("第一个 case")
	case "b", "c":
		fmt.Println("第二个 case")
	default:
		fmt.Println("default")
	}
}
