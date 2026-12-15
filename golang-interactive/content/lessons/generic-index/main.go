package main

import (
	"fmt"
)

func first[S ~string | ~[]byte](s S) byte { return s[0] }

func main() {
	fmt.Println(first("A"))
}
