package main

import "fmt"

type Sample struct{ N int }

func (sample *Sample) SetN(n int) {
	sample.N = n
}

func main() {
	sample := Sample{N: 2}
	sample.SetN(4)
	fmt.Println(sample.N)
}
