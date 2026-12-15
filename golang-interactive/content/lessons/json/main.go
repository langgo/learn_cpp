package main

import (
	"encoding/json"
	"fmt"
	"os"
)

type Sample struct {
	Label string `json:"label"`
	N     int    `json:"n"`
}

func main() {
	var sample Sample
	if err := json.NewDecoder(os.Stdin).Decode(&sample); err != nil {
		fmt.Println("JSON 无效")
		return
	}
	fmt.Println(sample.Label, sample.N)
}
