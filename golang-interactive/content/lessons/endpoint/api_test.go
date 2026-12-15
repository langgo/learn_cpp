package main

import (
	"encoding/json"
	"net/http"
	"net/http/httptest"
	"strings"
	"testing"
)

func TestSummary(t *testing.T) {
	cases := []struct {
		name   string
		method string
		body   string
		status int
		want   Summary
	}{
		{"multiple samples", "POST", `[{"n":2,"factor":250},{"n":1,"factor":120}]`, 200, Summary{2, 620}},
		{"empty array", "POST", `[]`, 200, Summary{0, 0}},
		{"zero factor", "POST", `[{"n":1,"factor":0}]`, 200, Summary{1, 0}},
		{"invalid n", "POST", `[{"n":0,"factor":250}]`, 400, Summary{}},
		{"missing factor", "POST", `[{"n":1}]`, 400, Summary{}},
		{"unknown field", "POST", `[{"n":1,"factor":250,"extra":0}]`, 400, Summary{}},
		{"null", "POST", `null`, 400, Summary{}},
		{"trailing value", "POST", `[] []`, 400, Summary{}},
		{"too large", "POST", "[]" + strings.Repeat(" ", bodyLimit), 413, Summary{}},
		{"wrong method", "GET", `[]`, 405, Summary{}},
	}
	for _, tc := range cases {
		t.Run(tc.name, func(t *testing.T) {
			req := httptest.NewRequest(tc.method, "/summary", strings.NewReader(tc.body))
			rec := httptest.NewRecorder()
			summary(rec, req)
			reply := rec.Result()
			defer reply.Body.Close()
			if reply.StatusCode != tc.status {
				t.Fatalf("status = %d, want %d", reply.StatusCode, tc.status)
			}
			if tc.status == http.StatusMethodNotAllowed && reply.Header.Get("Allow") != http.MethodPost {
				t.Fatalf("Allow = %q", reply.Header.Get("Allow"))
			}
			if tc.status != http.StatusOK {
				return
			}
			if got := reply.Header.Get("Content-Type"); got != "application/json" {
				t.Fatalf("Content-Type = %q", got)
			}
			var got Summary
			if err := json.NewDecoder(reply.Body).Decode(&got); err != nil {
				t.Fatal(err)
			}
			if got != tc.want {
				t.Fatalf("summary = %+v, want %+v", got, tc.want)
			}
		})
	}
}
