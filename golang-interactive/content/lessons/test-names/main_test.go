package main

import "testing"

func TestAdd(t *testing.T) {
	if got := 1 + 2; got != 3 {
		t.Fatalf("got %d", got)
	}
}
