package main

import (
	"encoding/json"
	"fmt"
	"strings"
)

func main() {
	d := json.NewDecoder(strings.NewReader("9007199254740993"))
	d.UseNumber()
	var v any
	if err := d.Decode(&v); err != nil {
		panic(err)
	}
	switch n := v.(type) {
	case float64:
		fmt.Printf("%T %.0f\n", n, n)
	default:
		fmt.Printf("%T %v\n", n, n)
	}
}
