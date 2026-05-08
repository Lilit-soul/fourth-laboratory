#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
#include <chrono>
#include <algorithm>

using namespace std;

// Глобальные переменные для состояния RC4
unsigned char S[256];
unsigned char i_idx;
unsigned char j_idx;

// Генерация ключа
string generateKey() {
    auto now = chrono::system_clock::now();
    auto duration = now.time_since_epoch();
    return to_string(duration.count());
}

// KSA - инициализация S-блока ключом
void initRC4(const string& key) {
    // Заполнение S-блока
    for (int idx = 0; idx < 256; ++idx) {
        S[idx] = idx;
    }
    
    // Перемешивание ключом
    int j_temp = 0;
    for (int idx = 0; idx < 256; ++idx) {
        j_temp = (j_temp + S[idx] + key[idx % key.length()]) % 256;
        swap(S[idx], S[j_temp]);
    }
    
    // Сброс счётчиков
    i_idx = 0;
    j_idx = 0;
}

// Генерация одного байта
unsigned char nextByte() {
    i_idx = (i_idx + 1) % 256;
    j_idx = (j_idx + S[i_idx]) % 256;
    swap(S[i_idx], S[j_idx]);
    return S[(S[i_idx] + S[j_idx]) % 256];
}

// Генерация числа в диапазоне
int nextInt(int min_val, int max_val) {
    if (min_val > max_val) swap(min_val, max_val);
    int range = max_val - min_val + 1;
    unsigned int val = 0;
    for (int b = 0; b < 4; ++b) { 
        val = (val << 8) | nextByte();    // Собираем 32-битное число
    }
    return min_val + (val % range);       // Преобразуем в диапазон
}

// Генерация массива
vector<int> generateArray(int N, int min_val, int max_val) {
    vector<int> result(N);
    for (int& val : result) {
        val = nextInt(min_val, max_val);
    }
    return result;
}

// Вывод S-блока
void printSBox() {
    cout << "\nS-БЛОК (таблица замен) - 256 байт" << endl;
    cout << "┌─────────┬─────────────────────────────────────────────────────────────────┐" << endl;
    cout << "│ Индексы │                     Значения (16 в строке)                      │" << endl;
    cout << "├─────────┼─────────────────────────────────────────────────────────────────┤" << endl;

    for (int row = 0; row < 16; row++) {
        cout << "│ " << setw(3) << row * 16 << "-" << setw(3) << (row * 16 + 15) << " │ ";
        for (int col = 0; col < 16; col++) {
            int idx = row * 16 + col;
            cout << setw(3) << (int)S[idx] << " ";
        }
        cout << "│" << endl;
    }

    cout << "└─────────┴─────────────────────────────────────────────────────────────────┘" << endl;
    cout << "Примечание: каждый столбец соответствует индексу от 0 до 15 внутри блока\n" << endl;
}

// Вывод состояния генератора
void printState() {
    cout << "i = " << (int)i_idx << " (0-255)" << endl;
    cout << "j = " << (int)j_idx << " (0-255)" << endl;
    cout << "S[i] = " << (int)S[i_idx] << endl;
    cout << "S[j] = " << (int)S[j_idx] << "\n" << endl;
}

// Вывод массива
void printArray(const vector<int>& arr, int N, int cols = 10) {
    cout << "Сгенерированный массив [" + to_string(N) + " чисел в диапазоне [100, 900]]: " << endl;
    
    int count = 0;
    for (int x : arr) {
        cout << setw(5) << x << " ";
        count++;
        if (count % cols == 0) {
            cout << endl;
        }
    }
    if (count % cols != 0) {
        cout << endl;
    }
}

int main() {
    int N;
    cout << "\nВведите количество генерируемых чисел N: ";
    cin >> N;
    
    if (N <= 0) {
        cout << "Ошибка: N должно быть положительным числом!" << endl;
        return 1;
    }
    
    cin.ignore();
    
    string key;
    cout << "Введите ключ (Enter для автоматической генерации): ";
    getline(cin, key);
    
    // Если ключ пустой — генерируем автоматически
    if (key.empty()) {
        key = generateKey();
        cout << "[INFO] Ключ не задан, сгенерирован автоматически: " << key << endl;
    } else {
        cout << "[INFO] Используется ключ: " << key << endl;
    }
    
    // Инициализация RC4
    initRC4(key);
    
    // Вывод S-блока
    printSBox();
    
    // Состояние ДО генерации
    cout << "Состояние генератора до генерации массива" << endl; 
    printState();
    
    vector<int> numbers = generateArray(N, 100, 900);
    
    cout << "Состояние генератора после генерации" << endl;
    printState();
    
    // Вывод результата
    printArray(numbers, N);
    
    return 0;
}
