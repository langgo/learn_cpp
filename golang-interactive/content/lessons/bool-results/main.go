package main

import (
	"fmt"
)

type Flag bool

func main() {
	flag := Flag(true)
	var out bool = flag == false
	fmt.Println(out)
}
