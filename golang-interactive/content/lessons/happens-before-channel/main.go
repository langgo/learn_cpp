package main

import (
	"fmt"
)

func main() {
	out := make(chan struct{})
	n := 0
	go func() { n = 3; close(out) }()
	<-out
	fmt.Println(n)
}
