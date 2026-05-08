#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <sstream>
#include <limits>
#include <set>

using namespace std;

// Очистка буфера ввода
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Проверка, является ли строка числом
bool isNumber(const string& s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!isdigit(c)) return false;
    }
    return true;
}

int inputNCandidates() {
    int n;
    cout << "Введите количество кандидатов: ";
    while (true) {
        string input;
        cin >> input;
        
        // Проверка на число
        if (!isNumber(input)) {
            cout << "Ошибка! Введите число: ";
            clearInput();
            continue;
        }
        
        n = stoi(input);
        if (n >= 2) break;
        cout << "Ошибка! Введите число >= 2: ";
    }
    cin.ignore();
    return n;
}

vector<string> inputNames(int n) {
    vector<string> names(n);
    cout << "Введите имена кандидатов через пробел: ";
    
    while (true) {
        string line;
        getline(cin, line);
        stringstream ss(line);
        
        vector<string> temp;
        string name;
        while (ss >> name) {
            temp.push_back(name);
        }
        
        // Проверка: ровно n имён
        if (temp.size() != (size_t)n) {
            cout << "Ошибка! Введите ровно " << n << " имён (сейчас " << temp.size() << "). Попробуйте снова: ";
            continue;
        }
        
        // Проверка: нет пустых имён
        bool hasEmpty = false;
        for (const string& s : temp) {
            if (s.empty()) {
                hasEmpty = true;
                break;
            }
        }
        if (hasEmpty) {
            cout << "Ошибка! Имена не могут быть пустыми. Попробуйте снова: ";
            continue;
        }
        
        // Проверка: нет повторяющихся имён
        set<string> uniqueNames(temp.begin(), temp.end());
        if (uniqueNames.size() != (size_t)n) {
            cout << "Ошибка! Имена не должны повторяться. Попробуйте снова: ";
            continue;
        }
        
        // Все проверки пройдены
        names = temp;
        break;
    }
    
    return names;
}

int inputGroups() {
    int g;
    cout << "Введите количество групп избирателей: ";
    while (true) {
        string input;
        cin >> input;
        
        if (!isNumber(input)) {
            cout << "Ошибка! Введите число: ";
            clearInput();
            continue;
        }
        
        g = stoi(input); // из строки в число
        if (g >= 1) break;
        cout << "Ошибка! Введите положительное число (>= 1): ";
    }
    return g;
}

map<string, int> buildMap(const vector<string>& names) {
    map<string, int> m;
    for (size_t i = 0; i < names.size(); i++) {
        m[names[i]] = i;
    }
    return m;
}

vector<int> inputByNames(int n, const map<string, int>& m) {
    vector<int> pref(n);
    cout << "Порядок предпочтений (введите имена через пробел): ";
    
    while (true) {
        string line;
        cin.ignore();
        getline(cin, line);
        stringstream ss(line);
        
        vector<string> inputNames;
        string name;
        while (ss >> name) {
            inputNames.push_back(name);
        }
        
        // Проверка: ровно n имён
        if (inputNames.size() != (size_t)n) {
            cout << "Ошибка! Введите ровно " << n << " имён (сейчас " << inputNames.size() << "). Попробуйте снова: ";
            continue;
        }
        
        // Проверка: все имена есть в списке кандидатов
        bool allValid = true;
        for (size_t i = 0; i < inputNames.size(); i++) {
            auto it = m.find(inputNames[i]);
            if (it == m.end()) {
                cout << "Ошибка! Кандидат '" << inputNames[i] << "' не найден. Попробуйте снова.\n";
                allValid = false;
                break;
            }
            pref[i] = it->second;
        }
        
        // Проверка: нет повторяющихся имён в предпочтениях
        set<string> uniqueCheck(inputNames.begin(), inputNames.end());
        if (allValid && uniqueCheck.size() != (size_t)n) {
            cout << "Ошибка! Имена в предпочтениях не должны повторяться. Попробуйте снова.\n";
            allValid = false;
        }
        
        if (allValid) {
            return pref;
        }
    }
}

void addGroup(int num, int cnt, const map<string, int>& m, int n, vector<vector<int>>& votes, int& total) {
    
    vector<int> pref = inputByNames(n, m);
    
    for (int c = 0; c < cnt; c++) {
        votes.push_back(pref);
        total++;
    }
}

void inputData(int& n, vector<string>& names, vector<vector<int>>& votes) {
    n = inputNCandidates();
    names = inputNames(n);
    
    map<string, int> m = buildMap(names);
    
    int groups = inputGroups();
    
    votes.clear();
    int total = 0;
    
    for (int g = 0; g < groups; g++) {
        int cnt;
        cout << "\nГруппа " << g + 1 << ", количество избирателей: ";
        
        while (true) {
            string input;
            cin >> input;
            
            if (!isNumber(input)) {
                cout << "Ошибка! Введите число: ";
                clearInput();
                continue;
            }
            
            cnt = stoi(input);
            if (cnt >= 1) break;
            cout << "Ошибка! Введите положительное число (>= 1): ";
        }
        
        addGroup(g + 1, cnt, m, n, votes, total);
    }
    
    cout << "\nВсего избирателей: " << total << endl;
}

// МЕТОД БОРДА
vector<int> calcBorda(int n, const vector<vector<int>>& votes) {
    vector<int> scores(n, 0);
    for (const auto& v : votes) {
        int pos = 0;
        for (int c : v) {
            scores[c] += n - 1 - pos;
            pos++;
        }
    }
    return scores;
}

int getBordaWinner(const vector<int>& scores) {
    int w = 0;
    for (size_t i = 1; i < scores.size(); i++) {
        if (scores[i] > scores[w]) w = i;
    }
    return w;
}

// МЕТОД КОНДОРСЕ
vector<vector<int>> calcMatrix(int n, const vector<vector<int>>& votes) { // матрица побед
    vector<vector<int>> matrix(n, vector<int>(n, 0));
    for (const auto& v : votes) {
        for (size_t a = 0; a < v.size(); a++) {
            for (size_t b = a + 1; b < v.size(); b++) {
                matrix[v[a]][v[b]]++;  // v[a] выше v[b]
            }
        }
    }
    return matrix;
}

int getCondorcetWinner(int n, const vector<vector<int>>& matrix) {
    for (int i = 0; i < n; i++) {
        bool wins = true;
        for (int j = 0; j < n; j++) {
            if (i != j && matrix[i][j] <= matrix[j][i]) {
                wins = false; // i проиграл j или ничья
                break;
            }
        }
        if (wins) return i; // i победил всех
    }
    return -1; // победителя нет (парадокс Кондорсе)
}

// Вывод
void printResults(int n, const vector<string>& names, const vector<int>& borda, int bordaW, int condorcetW) {

    cout << "\nРЕЗУЛЬТАТЫ ГОЛОСОВАНИЯ" << endl;
    cout << "\nМЕТОД БОРДА:" << endl;

    for (int i = 0; i < n; i++) {
        cout << "   " << names[i] << ": " << borda[i] << " очков" << endl;
    }
    cout << "Победитель: " << names[bordaW] << endl;
    
    cout << "\nМЕТОД КОНДОРСЕ:" << endl;
    if (condorcetW != -1) {
        cout << "Победитель: " << names[condorcetW] << endl;
    } else {
        cout << "Победитель не определён (парадокс Кондорсе)" << endl;
    }
    
}

int main() {
    
    int n;
    vector<string> names;
    vector<vector<int>> votes;
    
    inputData(n, names, votes);
    
    if (votes.empty()) {
        cout << "Нет корректных данных!\n";
        return 1;
    }
    
    vector<int> borda = calcBorda(n, votes);
    int bordaW = getBordaWinner(borda);
    
    vector<vector<int>> matrix = calcMatrix(n, votes);
    int condorcetW = getCondorcetWinner(n, matrix);
    
    printResults(n, names, borda, bordaW, condorcetW);
    
    return 0;
}
