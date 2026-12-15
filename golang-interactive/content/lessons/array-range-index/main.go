package main

import (
	"fmt"
)

func main() {
	var p *[2]int
	for i := range *p {
		fmt.Println(i)
	}
}
