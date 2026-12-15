package main

import (
	"fmt"
)

func count(s string) int { return len(s) }

func main() {
	count("go")
	fmt.Println("ready")
}
