package main

import "fmt"

type Numbers []int

func main() {
	s := make(Numbers, 2, 4)
	t := s[:3]
	fmt.Printf("%d %d %T\n", len(t), cap(t), t)
}
