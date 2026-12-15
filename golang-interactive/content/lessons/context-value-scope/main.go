package main

import (
	"context"
	"fmt"
)

type key string

func main() {
	const label key = "label"
	parent := context.WithValue(context.Background(), label, "parent")
	child := context.WithValue(parent, label, "child")
	fmt.Println(parent.Value(label), child.Value(label))
}
