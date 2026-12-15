package main

import "fmt"

func main() {
	items := []int{100, 250}
	items = append(items, 300)
	total := 0
	for _, value := range items {
		total += value
	}
	fmt.Println(len(items), total)
}
