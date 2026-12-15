package main

import (
	"fmt"
)

type BadText struct{}

func (BadText) Error() string { return "bad text" }

func main() {
	var value any = BadText{}
	switch value.(type) {
	case error:
		fmt.Println("interface")
	case BadText:
		fmt.Println("concrete")
	}
}
