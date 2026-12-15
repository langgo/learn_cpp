package main

import (
	"encoding/json"
	"fmt"
)

func main() {
	var v struct {
		N int
		M map[string]int
	}
	raw := `{"N":1,"M":{"x":2,"old":9},"N":3,"M":{"x":4}}`
	err := json.Unmarshal([]byte(raw), &v)
	old, ok := v.M["old"]
	fmt.Println(err == nil, v.N, v.M["x"], old, ok)
}
