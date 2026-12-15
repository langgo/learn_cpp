package main

import (
	"fmt"
	"time"
)

func main() {
	timer := time.NewTimer(0)
	<-timer.C
	wasActive := timer.Reset(0)
	fmt.Println(wasActive)
	if true {
		<-timer.C
		fmt.Println("again")
	}
}
