package main

import (
	"fmt"
	"strings"
)

func main() {
	r := strings.NewReplacer("ab", "X", "a", "Y", "X", "Z")
	fmt.Println(r.Replace("aba/X"))
}
