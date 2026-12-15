package main

import (
	"fmt"
	"net/http"
	"net/http/httptest"
)

func main() {
	mux := http.NewServeMux()
	mux.HandleFunc("GET /samples/{id}", func(w http.ResponseWriter, r *http.Request) {
		id := r.PathValue("id")
		format := r.URL.Query().Get("format")
		fmt.Fprintf(w, "%s %q\n", id, format)
	})

	req := httptest.NewRequest("GET", "/samples/A17?format=short", nil)
	rec := httptest.NewRecorder()
	mux.ServeHTTP(rec, req)
	fmt.Println(rec.Result().StatusCode)
	fmt.Print(rec.Body.String())
}
