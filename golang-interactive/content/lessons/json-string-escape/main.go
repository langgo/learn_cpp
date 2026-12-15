package main

import (
	"encoding/json"
	"fmt"
	"strconv"
)

func main() {
	s := "\x01"
	quoted := strconv.Quote(s)
	encoded, err := json.Marshal(s)
	if err != nil {
		fmt.Println(err)
		return
	}
	fmt.Println(quoted, json.Valid([]byte(quoted)))
	fmt.Println(string(encoded), json.Valid(encoded))
}
