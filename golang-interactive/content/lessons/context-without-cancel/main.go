package main

import (
	"context"
	"fmt"
)

type key int

func main() {
	const k key = 0
	parent, cancel := context.WithCancel(context.WithValue(context.Background(), k, "go"))
	child := context.WithoutCancel(parent)
	cancel()
	fmt.Println(child.Value(k), child.Err(), child.Done() == nil)
}
