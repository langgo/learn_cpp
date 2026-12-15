package main

import (
	"fmt"
	"net/http"
)

func main() {
	headers := http.Header{}
	headers.Add("Accept", "text/plain")
	headers.Add("Accept", "application/json")
	fmt.Printf("%q\n", headers.Values("Accept"))
}
