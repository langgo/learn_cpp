package main

import (
	"fmt"
	"os"
)

func main() {
	var n, factor int
	n, err := fmt.Fscan(os.Stdin, &n, &factor)
	if err != nil {
		fmt.Println("读取失败", n)
		return
	}
	fmt.Println(n * factor)
}
