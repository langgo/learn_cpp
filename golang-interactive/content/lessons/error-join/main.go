package main

import (
	"errors"
	"fmt"
)

func main() {
	a, b := errors.New("a"), errors.New("b")
	err := errors.Join(nil, a, b)
	fmt.Println(errors.Is(err, a), errors.Is(err, b))
	fmt.Println(errors.Unwrap(err) == nil, errors.Join(nil, nil) == nil)
}
