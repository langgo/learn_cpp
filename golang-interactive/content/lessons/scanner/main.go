package main

import (
	"bufio"
	"fmt"
	"strings"
)

func main() {
	input := "A01\n" + strings.Repeat("x", 128*1024) + "\n"
	scanner := bufio.NewScanner(strings.NewReader(input))
	scanner.Buffer(nil, 64*1024)
	for scanner.Scan() {
		fmt.Println(len(scanner.Text()))
	}
	fmt.Println(scanner.Err() == nil)
}
