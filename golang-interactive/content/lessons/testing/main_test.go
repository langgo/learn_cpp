package main

import "testing"

func multiply(n, factor int) int {
	return n * factor
}

func TestSubtotal(t *testing.T) {
	cases := []struct {
		name            string
		n, factor, want int
	}{
		{"positive input", 2, 250, 500},
		{"zero input", 1, 0, 0},
	}
	for _, tc := range cases {
		t.Run(tc.name, func(t *testing.T) {
			if got := multiply(tc.n, tc.factor); got != tc.want {
				t.Fatalf("got %d, want %d", got, tc.want)
			}
		})
	}
}
