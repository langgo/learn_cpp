package main

import (
	"encoding/json"
	"fmt"
)

type X struct {
	N int `json:"n,omitempty"`
}

func main() {
	data, err := json.Marshal(X{})
	if err != nil {
		panic(err)
	}
	fmt.Println(string(data))
}
