package main

import (
	"fmt"
	"net/http"
	"net/http/httptest"
)

func summary(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodGet {
		w.Header().Set("Allow", http.MethodGet)
		http.Error(w, "method not allowed", http.StatusMethodNotAllowed)
		return
	}
	w.Header().Set("Content-Type", "application/json")
	fmt.Fprintln(w, `{"total":500}`)
}

func main() {
	req := httptest.NewRequest("GET", "/summary", nil)
	rec := httptest.NewRecorder()
	summary(rec, req)
	reply := rec.Result()
	fmt.Println(reply.StatusCode)
	fmt.Println(reply.Header.Get("Content-Type"))
	fmt.Print(rec.Body.String())
}
