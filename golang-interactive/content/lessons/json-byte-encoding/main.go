package main

import (
	"encoding/json"
	"fmt"
)

func main() {
	a := [2]byte{'A', 'B'}
	v := any(a[:])
	data, err := json.Marshal(v)
	if err != nil {
		panic(err)
	}
	fmt.Println(string(data))
}
