package main

import (
	"encoding/json"
	"fmt"
	"io"
	"os"
)

type Sample struct {
	N int `json:"n"`
}

func main() {
	decoder := json.NewDecoder(os.Stdin)
	decoder.DisallowUnknownFields()
	var sample *Sample
	if err := decoder.Decode(&sample); err != nil || sample == nil {
		fmt.Println("JSON 无效")
		return
	}
	var extra any
	if decoder.Decode(&extra) != io.EOF {
		fmt.Println("只允许一个 JSON 值")
		return
	}
	fmt.Println(sample.N)
}
