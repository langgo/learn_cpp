package main

import (
	"bufio"
	"fmt"
	"io"
	"strings"
)

func main() {
	r := io.MultiReader(strings.NewReader("ab"), strings.NewReader("cd\n"))
	scan := bufio.NewScanner(r)
	for scan.Scan() {
		fmt.Printf("%q\n", scan.Text())
	}
	if err := scan.Err(); err != nil {
		panic(err)
	}
}
