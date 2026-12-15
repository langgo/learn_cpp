package main

import "fmt"

type Sample struct {
	Label  string
	N      int
	Factor int
}

func main() {
	item := Sample{Label: "语", N: 2, Factor: 250}
	fmt.Println(item.Label, item.N*item.Factor)
}
