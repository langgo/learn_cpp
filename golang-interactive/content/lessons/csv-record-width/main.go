package main

import (
	"encoding/csv"
	"errors"
	"fmt"
	"strings"
)

func main() {
	r := csv.NewReader(strings.NewReader("a,b\nc\n"))
	r.FieldsPerRecord = 0
	for i := 0; i < 2; i++ {
		fields, err := r.Read()
		fmt.Println(fields, errors.Is(err, csv.ErrFieldCount))
	}
}
