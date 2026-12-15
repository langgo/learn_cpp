package main

import (
	"fmt"
)

type I interface{ M() }
type X struct{}

func (*X) M() {}

var _ I = (*X)(nil)

func main() {
	fmt.Println("ok")
}
