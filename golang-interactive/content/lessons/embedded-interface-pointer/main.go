package main

import "fmt"

type Getter interface{ Get() int }
type Setter interface{ Set(int) }

type Box struct {
	Getter
	setter *Setter
}

func main() {
	var b Box
	fmt.Println(b.Getter == nil, b.setter == nil)
}
