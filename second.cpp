#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <limits>
#include <set>

using namespace std;
using namespace chrono;

mt19937 gen(steady_clock::now().time_since_epoch().count());

// Вспомогательные функции
int RandomNumbers(int min, int max) {
    uniform_int_distribution<> dist(min, max);
    return dist(gen);
}

vector<int> createRandomArray(int size, int minVal, int maxVal) {
    vector<int> arr(size);
    for (int& val : arr) {
        val = RandomNumbers(minVal, maxVal);
    }
    return arr;
}

void printArray(const vector<int>& arr, const string& message) {
    cout << message;
    bool first = true;
    for (int x : arr) {
        if (!first) cout << ", ";
        cout << x;
        first = false;
    }
    cout << "\n" << endl;
}

// ПУНКТ 2
void greaterStats(const vector<int>& arr, int A) {
    int count = 0;
    unsigned long long product = 1;
    bool hasGreater = false;
    
    for (int x : arr) {
        if (x > A) {
            count++;
            product *= x;
            hasGreater = true;
        }
    }
    
    cout << "Количество элементов, больших " << A << ": " << count << endl;
    if (hasGreater) {
        cout << "Произведение: " << product << "\n" << endl;
    } else {
        cout << "Нет элементов, больших " << A << "\n" << endl;
    }
}

// ПУНКТ 3
vector<int> swapAdjacentPairs(const vector<int>& arr) {
    vector<int> result = arr;
    for (size_t i = 0; i < result.size() - 1; i += 2) {
        swap(result[i], result[i + 1]);
    }
    return result;
}

// ПУНКТ 4 - нахождение максимумов
int findSecondMax(const vector<int>& arr) {
    if (arr.size() < 2) return -1;
    
    int max1 = arr[0];
    int max2 = numeric_limits<int>::min();
    bool found = false;
    
    for (size_t i = 1; i < arr.size(); i++) {
        if (arr[i] > max1) {
            max2 = max1;
            max1 = arr[i];
            found = true;
        } else if (arr[i] > max2 && arr[i] != max1) {
            max2 = arr[i];
            found = true;
        }
    }
    
    return found ? max2 : max1;
}

int findThirdMin(const vector<int>& arr) {
    if (arr.size() < 3) return -1;
    
    set<int> uniqueElements(arr.begin(), arr.end());
    if (uniqueElements.size() < 3) return -1;
    
    auto it = uniqueElements.begin(); // Итератор на первый элемент
    advance(it, 2);                   // Сдвигаем на 2 позиции вперёд
    return *it;     
}

vector<int> filterBetween(const vector<int>& arr, int secondMax, int thirdMin) {
    vector<int> result;
    if (secondMax == -1 || thirdMin == -1 || secondMax <= thirdMin) {
        return result;
    }
    
    for (int x : arr) {
        if (x < secondMax && x > thirdMin) {
            result.push_back(x);
        }
    }
    return result;
}

// ПУНКТ 5
void sortDescending(vector<int>& arr) {
    sort(arr.begin(), arr.end(), greater<int>());
}

double calculateAverage(const vector<int>& arr) {
    double sum = 0;
    for (int x : arr) {
        sum += x;
    }
    return sum / arr.size();
}

vector<int> filterAboveAverage(const vector<int>& arr, double average) {
    vector<int> result;
    for (int x : arr) { 
        if (x > average) {
            result.push_back(x);
        }
    }
    return result;
}

long long calculateSum(const vector<int>& arr) {
    long long sum = 0;
    for (int x : arr) { 
        sum += x;
    }
    return sum;
}

int main() {
    // Пункт 1
    int n;
    cout << "Введите размер массива n (n ≥ 10): ";
    cin >> n;
    if (n < 10) n = 10;
    
    vector<int> arr = createRandomArray(n, 100, 900);
    printArray(arr, "Исходный массив [100, 900]: ");
    
    // Пункт 2
    int A;
    cout << "Введите число A: ";
    cin >> A;
    greaterStats(arr, A);
    
    // Пункт 3
    vector<int> swappedArr = swapAdjacentPairs(arr);
    printArray(swappedArr, "Массив после попарной замены: ");
    
    // Пункт 4
    int secondMax = findSecondMax(arr);
    int thirdMin = findThirdMin(arr);
    
    cout << "Второй максимальный: " << secondMax << endl;
    cout << "Третий минимальный: " << thirdMin << endl;
    
    vector<int> filteredArr = filterBetween(arr, secondMax, thirdMin);
    printArray(filteredArr, "Элементы между ними: ");
    
    // Пункт 5
    int m;
    cout << "Введите размер массива m (m ≥ 20): ";
    cin >> m;
    if (m < 20) m = 20;
    
    vector<int> arr2 = createRandomArray(m, 50, 150);
    printArray(arr2, "Исходный массив [50, 150]: ");
    
    sortDescending(arr2);
    cout << endl;
    printArray(arr2, "После сортировки по убыванию: ");
    
    double avg = calculateAverage(arr2);
    cout << "Среднее арифметическое: " << avg << "\n" << endl;
    
    vector<int> aboveAvg = filterAboveAverage(arr2, avg);
    printArray(aboveAvg, "Элементы выше среднего: ");
    
    long long sumOriginal = calculateSum(arr2);
    long long sumAbove = calculateSum(aboveAvg);
    
    cout << "\nСумма исходного массива: " << sumOriginal << endl;
    cout << "Сумма элементов выше среднего: " << sumAbove << endl;
    cout << "Сумма двух массивов: " << sumOriginal + sumAbove << endl;
    
    return 0;
}
