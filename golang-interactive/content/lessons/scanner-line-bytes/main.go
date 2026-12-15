package main

import (
	"bufio"
	"fmt"
	"strings"
)

func main() {
	input := "a\r\n\nb\rc\nz"
	scanner := bufio.NewScanner(strings.NewReader(input))
	for scanner.Scan() {
		fmt.Printf("%q\n", scanner.Text())
	}
	if err := scanner.Err(); err != nil {
		fmt.Println(err)
	}
}
