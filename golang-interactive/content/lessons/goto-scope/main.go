package main

import (
	"fmt"
)

func main() {
	x := 2
	goto label
label:
	fmt.Println(x)
}
