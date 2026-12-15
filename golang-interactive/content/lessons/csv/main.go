package main

import (
	"encoding/csv"
	"fmt"
	"io"
	"os"
	"sort"
	"strconv"
)

func main() {
	reader := csv.NewReader(os.Stdin)
	reader.FieldsPerRecord = 3
	if _, err := reader.Read(); err != nil {
		fmt.Println("缺少有效表头")
		return
	}
	totals := make(map[string]int)
	for {
		row, err := reader.Read()
		if err == io.EOF {
			break
		}
		if err != nil {
			fmt.Println("CSV 格式错误")
			return
		}
		n, err := strconv.Atoi(row[2])
		if err != nil || n < 1 {
			fmt.Println("数量无效")
			return
		}
		totals[row[1]] += n
	}
	keys := make([]string, 0, len(totals))
	for key := range totals {
		keys = append(keys, key)
	}
	sort.Strings(keys)
	for _, key := range keys {
		fmt.Println(key, totals[key])
	}
}
