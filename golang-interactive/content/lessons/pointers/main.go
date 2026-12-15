package main

import "fmt"

type Sample struct{ N int }

func setN(sample *Sample, n int) {
	sample.N = n
}

func main() {
	sample := Sample{N: 2}
	setN(&sample, 4)
	fmt.Println(sample.N)
}
