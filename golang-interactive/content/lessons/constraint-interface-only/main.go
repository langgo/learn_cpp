package main

import (
	"fmt"
)

type Integer interface{ ~int }

func f[T Integer](x T) T { return x }

func main() {
	fmt.Println(f(1))
}
