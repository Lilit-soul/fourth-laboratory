#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <algorithm>

using namespace std;
using namespace chrono;

random_device rd;
mt19937 rng(rd());

// Подсчёт очков за раунд
pair<int, int> getRoundScores(bool choice1, bool choice2) {
    if (choice1 && choice2) return {24, 24};
    if (choice1 && !choice2) return {0, 20};
    if (!choice1 && choice2) return {20, 0};
    return {4, 4};
}

//  3 АЛГОРИТМА

// 1. Случайная стратегия
bool randomStrategy(int round, const vector<bool>& self, const vector<bool>& enemy) {
    uniform_int_distribution<> dist(0, 1);
    return dist(rng) == 1;
}

// 2. Всегда предавать
bool alwaysDefect(int round, const vector<bool>& self, const vector<bool>& enemy) {
    return false;
}

// 3. Всегда сотрудничать
bool cooperate(int round, const vector<bool>& self, const vector<bool>& enemy) {
    return true;
}

//   ИГРА
struct GameResult {
    string name1, name2;
    int score1, score2;
    int rounds;
};

GameResult playGame(bool (*s1)(int, const vector<bool>&, const vector<bool>&), bool (*s2)(int, const vector<bool>&, const vector<bool>&),
                    const string& name1, const string& name2, int rounds) {
    
    vector<bool> history1, history2;
    int score1 = 0, score2 = 0;
    
    for (int r = 0; r < rounds; r++) {
        bool move1 = s1(r, history1, history2);
        bool move2 = s2(r, history2, history1);
        
        auto [s1score, s2score] = getRoundScores(move1, move2);
        score1 += s1score;
        score2 += s2score;
        
        history1.push_back(move1);
        history2.push_back(move2);
    }
    
    return {name1, name2, score1, score2, rounds};
}

// ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ

// Вывод результатов игры
void printGameResult(const GameResult& res) {
    cout << res.name1 << ": " << res.score1 << " очков" << endl;
    cout << res.name2 << ": " << res.score2 << " очков" << endl;
    
    if (res.score1 > res.score2) {
        cout << "Победитель: " << res.name1 << endl;
    } else if (res.score2 > res.score1) {
        cout << "Победитель: " << res.name2 << endl;
    } else {
        cout << "НИЧЬЯ!" << endl;
    }
}

// Структура для хранения информации об алгоритме
struct Algorithm {
    string name;
    bool (*strategy)(int, const vector<bool>&, const vector<bool>&);
    int totalScore;
    int wins;
    int losses;
};

// Запуск игры между двумя алгоритмами с обновлением статистики
void runGameBetween(Algorithm& a, Algorithm& b, int rounds) {
    cout << "\n--- " << a.name << " vs " << b.name << " ---" << endl;
    
    GameResult res = playGame(a.strategy, b.strategy, a.name, b.name, rounds);
    
    cout << a.name << ": " << res.score1 << " очков" << endl;
    cout << b.name << ": " << res.score2 << " очков" << endl;
    
    // Добавляем очки к общей сумме
    a.totalScore += res.score1;
    b.totalScore += res.score2;
    
    // Подсчёт побед/поражений
    if (res.score1 > res.score2) {
        a.wins++;
        b.losses++;
        cout << "Победитель: " << a.name << endl;
    } else if (res.score2 > res.score1) {
        b.wins++;
        a.losses++;
        cout << "Победитель: " << b.name << endl;
    } else {
        cout << "НИЧЬЯ!" << endl;
    }
}

int main() {
       
    // Случайное количество раундов от 100 до 200
    uniform_int_distribution<> roundDist(100, 200);
    int rounds = roundDist(rng);
    
    cout << "\nДИЛЕММА ЗАКЛЮЧЁННОГО - Сотрудничать или предать?\n" << endl;
    cout << "Количество раундов: " << rounds << endl;
    
    // Инициализация алгоритмов
    vector<Algorithm> algs = {
        {"Случайная", randomStrategy, 0, 0, 0},
        {"Всегда предавать", alwaysDefect, 0, 0, 0},
        {"Всегда сотрудничать", cooperate, 0, 0, 0}
    };
    
    // 3 игры (каждый с каждым)
    runGameBetween(algs[0], algs[1], rounds);  // Случайная vs Всегда предавать
    runGameBetween(algs[0], algs[2], rounds);  // Случайная vs Сотрудничать
    runGameBetween(algs[1], algs[2], rounds);  // Всегда предавать vs Сотрудничать
    
    cout << "\nИТОГОВЫЕ РЕЗУЛЬТАТЫ\n" << endl;
    
    for (const auto& a : algs) {
        cout << a.name << ": "
             << "очков = " << a.totalScore << ", "
             << "побед = " << a.wins << ", "
             << "поражений = " << a.losses << endl;
    }
    
    // Поиск лучшего по очкам
    int bestIndex = 0;
    for (size_t i = 1; i < algs.size(); i++) {
        if (algs[i].totalScore > algs[bestIndex].totalScore) {
            bestIndex = i;
        }
    }
    
    cout << "\nЛУЧШИЙ АЛГОРИТМ: " << algs[bestIndex].name << endl;
    
    return 0;
}
