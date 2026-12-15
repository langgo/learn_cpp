package main

import (
	"fmt"
	"path"
)

func main() {
	s := "a/b/"
	_, tail := path.Split(s)
	fmt.Printf("%q %q\n", path.Base(s), tail)
}
