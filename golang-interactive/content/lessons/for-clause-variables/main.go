package main

import (
	"fmt"
)

func main() {
	var refs []*int
	i := 7
	for i := 0; i < 4; i++ {
		refs = append(refs, &i)
		if i == 1 {
			i++
		}
	}
	fmt.Println(*refs[0], *refs[1], *refs[2])
	fmt.Println(i)
}
