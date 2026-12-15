package main

import (
	"fmt"
	"sort"
)

func main() {
	totals := map[string]int{"C": 30, "A": 10, "B": 20}
	keys := make([]string, 0, len(totals))
	for key := range totals {
		keys = append(keys, key)
	}
	sort.Strings(keys)
	for _, key := range keys {
		fmt.Println(key, totals[key])
	}
}
