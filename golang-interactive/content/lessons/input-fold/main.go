package main

import (
	"fmt"
	"os"
)

func main() {
	var count int
	if _, err := fmt.Fscan(os.Stdin, &count); err != nil || count < 0 || count > 100 {
		fmt.Println("输入无效")
		return
	}

	total := 0
	for i := 0; i < count; i++ {
		var n, factor int
		if _, err := fmt.Fscan(os.Stdin, &n, &factor); err != nil ||
			n < 1 || n > 100 || factor < 0 || factor > 10000 {
			fmt.Println("输入无效")
			return
		}
		total += n * factor
	}
	fmt.Println(total)
}
