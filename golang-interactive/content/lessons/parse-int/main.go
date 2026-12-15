package main

import (
	"fmt"
	"strconv"
)

func main() {
	id, err := strconv.Atoi("65")
	if err != nil {
		fmt.Println("不是有效的十进制编号")
		return
	}
	fmt.Println("ID-" + strconv.Itoa(id))
}
