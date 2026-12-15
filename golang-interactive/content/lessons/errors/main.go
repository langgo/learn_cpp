package main

import (
	"errors"
	"fmt"
)

func multiply(n, factor int) (int, error) {
	if n <= 0 {
		return 0, errors.New("n 必须为正")
	}
	return n * factor, nil
}

func main() {
	value, err := multiply(0, 3)
	if err != nil {
		fmt.Println(err)
		_, another := multiply(-1, 3)
		fmt.Println(err == another)
		return
	}
	fmt.Println(value)
}
