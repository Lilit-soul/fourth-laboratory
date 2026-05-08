package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
	"strings"
)

func isNumber(s string) bool {
	if len(s) == 0 {
		return false
	}
	for _, c := range s {
		if c < '0' || c > '9' {
			return false
		}
	}
	return true
}

func inputNCandidates() int {
	reader := bufio.NewReader(os.Stdin)
	for {
		fmt.Print("Введите количество кандидатов: ")
		input, _ := reader.ReadString('\n')
		input = strings.TrimSpace(input)

		if !isNumber(input) {
			fmt.Println("Ошибка! Введите число:")
			continue
		}

		n, _ := strconv.Atoi(input)
		if n >= 2 {
			return n
		}
		fmt.Println("Ошибка! Введите число >= 2:")
	}
}

func inputNames(n int) []string {
	reader := bufio.NewReader(os.Stdin)
	for {
		fmt.Print("Введите имена кандидатов через пробел: ")
		line, _ := reader.ReadString('\n')
		line = strings.TrimSpace(line)
		parts := strings.Fields(line)

		if len(parts) != n {
			fmt.Printf("Ошибка! Введите ровно %d имён (сейчас %d). Попробуйте снова:\n", n, len(parts))
			continue
		}

		unique := make(map[string]bool)
		hasEmpty := false
		for _, name := range parts {
			if name == "" {
				hasEmpty = true
				break
			}
			unique[name] = true
		}

		if hasEmpty {
			fmt.Println("Ошибка! Имена не могут быть пустыми. Попробуйте снова:")
			continue
		}

		if len(unique) != n {
			fmt.Println("Ошибка! Имена не должны повторяться. Попробуйте снова:")
			continue
		}

		return parts
	}
}

func buildMap(names []string) map[string]int {
	m := make(map[string]int)
	for i, name := range names {
		m[name] = i
	}
	return m
}

func inputPreferences(n int, nameMap map[string]int) []int {
	reader := bufio.NewReader(os.Stdin)
	for {
		fmt.Print("Порядок предпочтений (введите имена через пробел): ")
		line, _ := reader.ReadString('\n')
		line = strings.TrimSpace(line)
		parts := strings.Fields(line)

		if len(parts) != n {
			fmt.Printf("Ошибка! Введите ровно %d имён (сейчас %d). Попробуйте снова:\n", n, len(parts))
			continue
		}

		pref := make([]int, n)
		seen := make(map[string]bool)
		valid := true

		for i, name := range parts {
			idx, exists := nameMap[name]
			if !exists {
				fmt.Printf("Ошибка! Кандидат '%s' не найден. Попробуйте снова.\n", name)
				valid = false
				break
			}
			if seen[name] {
				fmt.Println("Ошибка! Имена в предпочтениях не должны повторяться. Попробуйте снова.")
				valid = false
				break
			}
			seen[name] = true
			pref[i] = idx
		}

		if valid {
			return pref
		}
	}
}

func inputGroups() int {
	reader := bufio.NewReader(os.Stdin)
	for {
		fmt.Print("Введите количество групп избирателей: ")
		input, _ := reader.ReadString('\n')
		input = strings.TrimSpace(input)

		if !isNumber(input) {
			fmt.Println("Ошибка! Введите число:")
			continue
		}

		g, _ := strconv.Atoi(input)
		if g >= 1 {
			return g
		}
		fmt.Println("Ошибка! Введите положительное число (>= 1):")
	}
}

func inputData() (int, []string, [][]int) {
	n := inputNCandidates()
	names := inputNames(n)
	nameMap := buildMap(names)

	groups := inputGroups()
	var votes [][]int

	for g := 0; g < groups; g++ {
		reader := bufio.NewReader(os.Stdin)
		var cnt int
		for {
			fmt.Printf("\nГруппа %d, количество избирателей: ", g+1)
			input, _ := reader.ReadString('\n')
			input = strings.TrimSpace(input)

			if !isNumber(input) {
				fmt.Println("Ошибка! Введите число:")
				continue
			}

			cnt, _ = strconv.Atoi(input)
			if cnt >= 1 {
				break
			}
			fmt.Println("Ошибка! Введите положительное число (>= 1):")
		}

		fmt.Printf("Группа %d, ", g+1)
		pref := inputPreferences(n, nameMap)

		for c := 0; c < cnt; c++ {
			votes = append(votes, pref)
		}
	}

	fmt.Printf("\nВсего избирателей: %d\n", len(votes))
	return n, names, votes
}

func calcBorda(n int, votes [][]int) []int {
	scores := make([]int, n)
	for _, v := range votes {
		for pos, c := range v {
			scores[c] += n - 1 - pos
		}
	}
	return scores
}

func getBordaWinner(scores []int) int {
	winner := 0
	for i := 1; i < len(scores); i++ {
		if scores[i] > scores[winner] {
			winner = i
		}
	}
	return winner
}

func calcMatrix(n int, votes [][]int) [][]int {
	matrix := make([][]int, n)
	for i := range matrix {
		matrix[i] = make([]int, n)
	}

	for _, v := range votes {
		for a := 0; a < len(v); a++ {
			for b := a + 1; b < len(v); b++ {
				matrix[v[a]][v[b]]++
			}
		}
	}
	return matrix
}

func getCondorcetWinner(n int, matrix [][]int) int {
	for i := 0; i < n; i++ {
		wins := true
		for j := 0; j < n; j++ {
			if i != j && matrix[i][j] <= matrix[j][i] {
				wins = false
				break
			}
		}
		if wins {
			return i
		}
	}
	return -1
}

func printResults(names []string, borda []int, bordaW int, condorcetW int) {
	fmt.Println("\nРЕЗУЛЬТАТЫ ГОЛОСОВАНИЯ")
	fmt.Println("\nМЕТОД БОРДА:")
	for i, name := range names {
		fmt.Printf("   %s: %d очков\n", name, borda[i])
	}
	fmt.Printf("Победитель: %s\n", names[bordaW])

	fmt.Println("\nМЕТОД КОНДОРСЕ:")
	if condorcetW != -1 {
		fmt.Printf("Победитель: %s\n", names[condorcetW])
	} else {
		fmt.Println("Победитель не определён (парадокс Кондорсе)")
	}
}

func main() {
	n, names, votes := inputData()

	if len(votes) == 0 {
		fmt.Println("Нет корректных данных!")
		return
	}

	borda := calcBorda(n, votes)
	bordaW := getBordaWinner(borda)

	matrix := calcMatrix(n, votes)
	condorcetW := getCondorcetWinner(n, matrix)

	printResults(names, borda, bordaW, condorcetW)
}
