package main

import (
	"fmt"
)

func main() {
	a := struct {
		N int `x`
	}{1}
	b := struct {
		N int `x`
	}{1}
	fmt.Println(a == b)
}
