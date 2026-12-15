package main

import (
	"fmt"
	"sync"
)

func main() {
	var group sync.WaitGroup
	out := make(chan int, 1)
	group.Go(func() { out <- 2 })
	group.Wait()
	close(out)
	fmt.Println(<-out)
}
