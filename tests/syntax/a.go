package main

import (
	"fmt"
	"os"
)

type Shape interface{ Area() float64 }
type Square struct {
	Side float64 `json:"side"`
}

func (s *Square) Area() float64 { return s.Side * s.Side }

func Map[T, U any](xs []T, f func(T) U) (out []U) {
	for _, x := range xs {
		out = append(out, f(x))
	}
	return
}

func main() {
	ch := make(chan int, 1)
	go func() { ch <- 0x1F }()
	select {
	case n := <-ch:
		fmt.Printf("%d %v\n", n, Map([]int{1, 2}, func(i int) string { return fmt.Sprint(i) }))
	default:
		os.Exit(1)
	}
}
