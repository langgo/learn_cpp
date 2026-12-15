package main

import (
	"context"
	"fmt"
)

func main() {
	ctx, cancel := context.WithCancel(context.Background())
	cancel()
	out := make(chan int)
	select {
	case out <- 1:
		fmt.Println("sent")
	case <-ctx.Done():
		fmt.Println(ctx.Err())
	}
}
