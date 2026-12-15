package main

import (
	"fmt"
	"sync"
)

func main() {
	var work sync.WaitGroup
	work.Add(2)
	work.Done()
	work.Done()
	work.Wait()
	fmt.Println("finished")
}
