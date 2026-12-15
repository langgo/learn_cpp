package main

import (
	"fmt"
)

func pair() (string, int)  { return "a", 2 }
func show(s string, n int) { fmt.Println(s, n) }

func main() {
	show(pair())
}
