package main

import (
	"fmt"
)

func f[T interface{ ~int | ~string }](v T) T { return v }

func main() {
	fmt.Println(f("x"))
}
