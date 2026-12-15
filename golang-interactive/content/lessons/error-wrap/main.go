package main

import (
	"errors"
	"fmt"
)

var errValue = errors.New("值必须为正")

func validate(n int) error {
	if n < 1 {
		return fmt.Errorf("check: %w", errValue)
	}
	return nil
}

func main() {
	err := validate(0)
	fmt.Println(err)
	fmt.Println(errors.Is(err, errValue))
}
