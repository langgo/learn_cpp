package main

import (
	"fmt"
)

func value() int { fmt.Println("evaluated"); return 1 }

func main() {
	ch := make(chan int)
	select {
	case ch <- value():
		fmt.Println("sent")
	default:
		fmt.Println("default")
	}
}
