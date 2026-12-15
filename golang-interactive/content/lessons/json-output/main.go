package main

import (
	"encoding/json"
	"fmt"
)

func main() {
	var items []string
	data, err := json.Marshal(items)
	if err != nil {
		fmt.Println(err)
		return
	}
	fmt.Println(string(data))
}
