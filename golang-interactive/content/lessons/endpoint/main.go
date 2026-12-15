package main

import (
	"bufio"
	"encoding/json"
	"errors"
	"fmt"
	"io"
	"net/http"
	"net/http/httptest"
	"os"
	"strings"
	"time"
)

type Sample struct {
	N      int  `json:"n"`
	Factor *int `json:"factor"`
}

type Summary struct {
	Count int `json:"count"`
	Total int `json:"total"`
}

const bodyLimit = 4096

func readSamples(reader io.Reader) ([]Sample, error) {
	decoder := json.NewDecoder(reader)
	decoder.DisallowUnknownFields()
	var samples []Sample
	if err := decoder.Decode(&samples); err != nil {
		return nil, err
	}
	if samples == nil {
		return nil, errors.New("expected an array")
	}
	var extra any
	if err := decoder.Decode(&extra); err != io.EOF {
		if err == nil {
			err = errors.New("extra JSON value")
		}
		return nil, err
	}
	return samples, nil
}

func summarize(samples []Sample) (Summary, error) {
	if len(samples) > 100 {
		return Summary{}, errors.New("too many samples")
	}
	result := Summary{Count: len(samples)}
	for _, sample := range samples {
		if sample.N < 1 || sample.N > 100 ||
			sample.Factor == nil || *sample.Factor < 0 || *sample.Factor > 10000 {
			return Summary{}, errors.New("invalid sample")
		}
		result.Total += sample.N * *sample.Factor
	}
	return result, nil
}

func summary(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodPost {
		w.Header().Set("Allow", http.MethodPost)
		http.Error(w, "method not allowed", http.StatusMethodNotAllowed)
		return
	}
	body := http.MaxBytesReader(w, r.Body, bodyLimit)
	defer body.Close()
	samples, err := readSamples(body)
	if err != nil {
		var limit *http.MaxBytesError
		if errors.As(err, &limit) {
			http.Error(w, "body too large", http.StatusRequestEntityTooLarge)
			return
		}
		http.Error(w, "invalid samples", http.StatusBadRequest)
		return
	}
	result, err := summarize(samples)
	if err != nil {
		http.Error(w, "invalid samples", http.StatusBadRequest)
		return
	}
	w.Header().Set("Content-Type", "application/json")
	if err := json.NewEncoder(w).Encode(result); err != nil {
		fmt.Fprintln(os.Stderr, err)
	}
}

func main() {
	if len(os.Args) == 2 && os.Args[1] == "serve" {
		mux := http.NewServeMux()
		mux.HandleFunc("/summary", summary)
		server := &http.Server{Addr: "127.0.0.1:8080", Handler: mux, ReadHeaderTimeout: 3 * time.Second}
		if err := server.ListenAndServe(); err != nil {
			fmt.Fprintln(os.Stderr, err)
		}
		return
	}
	input := bufio.NewReader(os.Stdin)
	method, err := input.ReadString('\n')
	if err != nil {
		fmt.Println("第一行需提供方法")
		return
	}
	req := httptest.NewRequest(strings.TrimSpace(method), "/summary", input)
	rec := httptest.NewRecorder()
	summary(rec, req)
	fmt.Println(rec.Code)
	fmt.Println(rec.Result().Header.Get("Content-Type"))
	fmt.Print(rec.Body.String())
}
