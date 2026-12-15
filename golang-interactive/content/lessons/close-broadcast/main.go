package main

import (
	"fmt"
)

func main() {
	signal := make(chan struct{})
	done := make(chan bool, 2)
	n := 2
	for range n {
		go func() { _, ok := <-signal; done <- ok }()
	}
	close(signal)
	for range n {
		fmt.Println(<-done)
	}
}
