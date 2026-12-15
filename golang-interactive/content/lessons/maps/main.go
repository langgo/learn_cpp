package main

import "fmt"

func main() {
	table := map[string]int{"语": 0}
	count, ok := table["语"]
	fmt.Println(count, ok)
}
