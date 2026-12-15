package main

import "fmt"

type Valued interface {
	Value() int
}

type Sample struct{ N int }

func (sample Sample) Value() int { return sample.N * 250 }

func report(item Valued) int { return item.Value() }

func main() {
	fmt.Println(report(Sample{N: 3}))
}
