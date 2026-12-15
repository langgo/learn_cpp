package main

import (
	"fmt"
	"time"
)

func parse(text string) time.Time {
	v, err := time.Parse(time.RFC3339, text)
	if err != nil {
		panic(err)
	}
	return v
}

func main() {
	a := parse("2025-01-01T09:00:00+08:00")
	b := parse("2025-01-01T01:00:00Z")
	fmt.Println(a.Equal(b))
}
