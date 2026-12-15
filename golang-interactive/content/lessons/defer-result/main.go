package main

import (
	"fmt"
)

func f() (n int) {
	defer func() { n += 1 }()
	return 2
}

func local() int {
	n := 2
	defer func() { n++ }()
	return n
}

func main() {
	fmt.Println(f(), local())
}
