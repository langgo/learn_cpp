package main

import (
	"fmt"
)

func main() {
	items := [2]string{"a", "b"}
	p := &items
	for i, v := range p {
		fmt.Println(i, v)
	}
}
