package main

import (
	"errors"
	"fmt"
	"io"
	"strings"
)

type reject struct{}

func (reject) Write([]byte) (int, error) { return 0, errors.New("stop") }

func main() {
	var out strings.Builder
	w := io.MultiWriter(reject{}, &out)
	n, err := w.Write([]byte("go"))
	fmt.Printf("%d %v %q\n", n, err, out.String())
}
