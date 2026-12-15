package main

import (
	"encoding/base64"
	"fmt"
)

func main() {
	data := []byte("go")
	encoded := base64.RawStdEncoding.EncodeToString(data)
	_, stdErr := base64.StdEncoding.DecodeString(encoded)
	_, rawErr := base64.RawStdEncoding.DecodeString(encoded)
	fmt.Println(encoded)
	fmt.Println(stdErr == nil, rawErr == nil)
}
