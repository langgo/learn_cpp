package main

import (
	"fmt"
	"net/http/httptest"
	"strings"
)

func main() {
	r := httptest.NewRequest("POST", "/?word=query", strings.NewReader("word=body"))
	r.Header.Set("Content-Type", "application/x-www-form-urlencoded")
	fmt.Printf("%q %q %q\n", r.FormValue("word"), r.PostFormValue("word"), r.URL.Query().Get("word"))
}
