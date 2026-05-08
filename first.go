package main

import (
	"fmt"
	"math"
)

// Глобальные счётчики итераций
var newtonIterations int
var fixedIterations int
var bisectionIterations int

// f(x) = sin(x) - 2x - 1
func f(x float64) float64 {
	return math.Sin(x) - 2*x - 1
}

// df(x) = cos(x) - 2
func df(x float64) float64 {
	return math.Cos(x) - 2
}

// phi(x) = (sin(x) - 1) / 2
func phi(x float64) float64 {
	return (math.Sin(x) - 1) / 2
}

// Сравнение скоростей сходимости
func compareSpeed(iter1, iter2, iter3 int) {
	fmt.Println("\nСкорость сходимости (итераций до ε=1e-4):")
	fmt.Printf("Ньютона: %d ← самый быстрый\n", iter1)
	fmt.Printf("Простых итераций: %d\n", iter2)
	fmt.Printf("Метод половинного деления (бисекция): %d ← самый медленный\n", iter3)

	if iter1 > 0 && iter3 > 0 && iter1*2 < iter3 {
		fmt.Printf("\nНьютон быстрее бисекции в %d раз\n", iter3/iter1)
	}
}

func bisection(a, b, eps float64) {
	fmt.Println("\nМетод половинного деления")
	fmt.Println("N\ta\t\tb\t\tb-a")

	results := make([]float64, 0)

	n := 0
	var c float64

	for (b - a) > eps {
		c = (a + b) / 2
		fmt.Printf("%d\t%.6f\t%.6f\t%.6f\n", n, a, b, b-a)

		results = append(results, a)
		results = append(results, b)
		results = append(results, b-a)

		if f(a)*f(c) < 0 {
			b = c
		} else {
			a = c
		}
		n++
	}

	root := (a + b) / 2
	fmt.Printf("%d\t%.6f\t%.6f\t%.6f\n", n, a, b, b-a)
	fmt.Printf("Корень: %.6f, f(x) = %.6f\n", root, f(root))
	bisectionIterations = n
}

func newton(x0, eps float64) {
	fmt.Println("\nМетод Ньютона")
	fmt.Println("N\tx_n\t\tx_{n+1}\t\t|x_{n+1} - x_n|")

	approximations := make([]float64, 0)

	n := 0
	x := x0
	var xNext float64

	for n < 100 {
		xNext = x - f(x)/df(x)
		fmt.Printf("%d\t%.6f\t%.6f\t%.6f\n", n, x, xNext, math.Abs(xNext-x))

		approximations = append(approximations, x)
		approximations = append(approximations, xNext)

		if math.Abs(xNext-x) < eps && math.Abs(f(xNext)) < eps {
			fmt.Printf("Корень: %.6f, f(x) = %.6f\n", x, f(x))
			newtonIterations = n + 1
			return
		}
		x = xNext
		n++
	}

	fmt.Printf("Корень: %.6f, f(x) = %.6f\n", x, f(x))
	newtonIterations = n
}

func fixedPoint(x0, eps float64) {
	fmt.Println("\nМетод простых итераций")
	fmt.Println("N\tx_n\t\tx_{n+1}\t\t|x_{n+1} - x_n|")

	iterationsData := make([]float64, 0)

	n := 0
	x := x0
	var xNext float64

	for n < 100 {
		xNext = phi(x)
		fmt.Printf("%d\t%.6f\t%.6f\t%.6f\n", n, x, xNext, math.Abs(xNext-x))

		iterationsData = append(iterationsData, x)
		iterationsData = append(iterationsData, xNext)

		if math.Abs(xNext-x) < eps && math.Abs(f(xNext)) < eps {
			fmt.Printf("Корень: %.6f, f(x) = %.6f\n", xNext, f(xNext))
			fixedIterations = n + 1
			return
		}
		x = xNext
		n++
	}

	fmt.Printf("Корень: %.6f, f(x) = %.6f\n", x, f(x))
	fixedIterations = n
}

func main() {
	eps := 1e-4

	// Отделённый корень: [-0.9, -0.8]
	a := -0.9
	b := -0.8

	bisection(a, b, eps)
	newton(-0.85, eps)
	fixedPoint(-0.85, eps)

	// Функция сравнения
	compareSpeed(newtonIterations, fixedIterations, bisectionIterations)
}
