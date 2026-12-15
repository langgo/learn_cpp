package main

import (
	"bytes"
	"encoding/csv"
	"fmt"
)

func main() {
	var dst bytes.Buffer
	w := csv.NewWriter(&dst)
	if err := w.WriteAll([][]string{{"a,b", "c"}}); err != nil {
		panic(err)
	}
	fmt.Printf("%q\n", dst.String())
}
