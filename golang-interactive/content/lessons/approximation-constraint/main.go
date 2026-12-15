package main

import (
	"fmt"
)

type Index int

func f[T interface{ ~int }](v T) T { return v }

func main() {
	fmt.Println(f(Index(3)))
}
