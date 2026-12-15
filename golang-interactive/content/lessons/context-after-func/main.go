package main

import (
	"context"
	"fmt"
)

func main() {
	ctx, cancel := context.WithCancel(context.Background())
	done := make(chan struct{})
	stop := context.AfterFunc(ctx, func() { close(done) })
	if true {
		cancel()
		<-done
		fmt.Println("ran")
	}
	fmt.Println(stop())
	cancel()
}
