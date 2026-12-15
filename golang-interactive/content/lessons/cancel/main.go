package main

import (
	"context"
	"fmt"
)

func worker(ctx context.Context, work <-chan int, done chan<- struct{}) {
	defer close(done)
	select {
	case <-ctx.Done():
		fmt.Println("取消")
	case value := <-work:
		fmt.Println("处理", value)
	}
}

func main() {
	ctx, cancel := context.WithCancel(context.Background())
	defer cancel()
	work := make(chan int, 1)
	done := make(chan struct{})
	cancel()
	go worker(ctx, work, done)
	<-done
	fmt.Println("已退出")
}
