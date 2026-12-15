package main

import (
	"encoding/hex"
	"fmt"
)

func main() {
	data, err := hex.DecodeString("6162zz")
	fmt.Printf("%q %t\n", data, err != nil)
}
