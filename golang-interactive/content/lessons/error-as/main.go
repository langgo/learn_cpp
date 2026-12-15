package main

import (
	"errors"
	"fmt"
)

type E struct{ N int }

func (e *E) Error() string { return "e" }

func main() {
	err := fmt.Errorf("wrap: %w", &E{2})
	var e *E
	fmt.Println(errors.As(err, &e))
}
