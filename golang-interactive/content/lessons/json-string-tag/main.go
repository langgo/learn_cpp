package main

import (
	"encoding/json"
	"fmt"
)

func main() {
	var v struct {
		N int `json:"n,string"`
	}
	err := json.Unmarshal([]byte("{\"n\":\"7\"}"), &v)
	fmt.Println(v.N, err == nil)
}
