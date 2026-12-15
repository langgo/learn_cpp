package main

import (
	"fmt"
	"time"
)

func main() {
	n := 3
	start := time.Unix(0, 0)
	delay := time.Duration(n)
	end := start.Add(delay)
	fmt.Println(end.Sub(start).Nanoseconds())
}
