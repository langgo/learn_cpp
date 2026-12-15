package main

import "fmt"

func main() {
	name := "Go语"
	count := 0
	for range name {
		count++
	}
	fmt.Println(len(name), count)
	fmt.Printf("%c %c\n", name[0], []rune(name)[2])
}
