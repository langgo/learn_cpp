package main

import (
	"fmt"
	"strings"
)

func show(items []string) {
	text := strings.Join(items, ",")
	back := strings.Split(text, ",")
	fmt.Printf("%q %d %q\n", text, len(back), back)
}

func main() {
	show([]string{})
	show([]string{""})
}
