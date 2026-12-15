package main

import "fmt"

type QuantityError struct{}

func (*QuantityError) Error() string { return "数量必须为正" }

func check(quantity int) error {
	var problem *QuantityError
	if quantity < 1 {
		problem = &QuantityError{}
	}
	return problem
}

func main() {
	fmt.Println(check(2) == nil)
	fmt.Println(check(0) == nil)
}
