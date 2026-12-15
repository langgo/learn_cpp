package main

import "fmt"

func main() {
	contributions := make(chan int, 2)
	go func() {
		defer close(contributions)
		contributions <- 250
		contributions <- 500
	}()
	totals := make(map[string]int)
	for value := range contributions {
		totals["tea"] += value
	}
	fmt.Println(len(totals), totals["tea"])
}
