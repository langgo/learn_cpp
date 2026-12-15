package main

import (
	"fmt"
)

func main() {
	n := 2
	{
		n := n + 1
		fmt.Println(n)
	}
}
