package main

import "fmt"

func main() {
	defer fmt.Println("结束")
	defer fmt.Println("写入日志")
	fmt.Println("开始")
	if true {
		return
	}
	fmt.Println("汇总")
}
