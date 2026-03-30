#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
#include <ctime>
#include <fstream>
#include <string>

void inputVectorFromKeyboard(std::vector<int>& v, const std::string& name) {
    int n;
    std::cout << "Введите кол-во элементов вектора " << name << ": ";
    std::cin >> n;

    std::cout << "Введите " << n << " целых чисел для вектора " << name << ": ";
    for (int i = 0; i < n; i++) {
        int x;
        std::cin >> x;
        v.push_back(x);
    }
}

void inputVectorRandom(std::vector<int>& v, const std::string& name) {
    std::srand(std::time(0));
    int n;
    std::cout << "Введите количество элементов вектора " << name << ": ";
    std::cin >> n;

    for (int i = 0; i < n; i++) {
        int x = std::rand() % 101;
        v.push_back(x);
    }

    std::cout << "Сгенерированные числа вектора " << name << ": ";
    for (int x : v) {
        std::cout << x << " ";
    }
    std::cout << std::endl;
}

void inputVectorFromFile(std::vector<int>& v, const std::string& filename) {
    std::ifstream file(filename.c_str());

    if (!file.is_open()) {
        std::cout << "Ошибка " << filename << std::endl;
        return;
    }

    int n;
    file >> n;

    for (int i = 0; i < n; i++) {
        int x;
        file >> x;
        v.push_back(x);
    }
    file.close();
}

void printVector(const std::vector<int>& v, const std::string& name) {
    std::cout << name << ": ";
    for (int x : v) {
        std::cout << x << " ";
    }
    std::cout << std::endl;
}

int main() {
    setlocale(LC_ALL, "rus");

    std::vector<int> V0;
    int N;
    std::vector<std::vector<int>> vectors;

    int choice;

    std::cout << "Ввод данных для вектора V0:\n";
    std::cout << "1 - с клавиатуры\n";
    std::cout << "2 - случайными числами\n";
    std::cout << "3 - из файла\n";
    std::cout << "Ваш выбор: ";
    std::cin >> choice;

    switch (choice) {
    case 1:
        inputVectorFromKeyboard(V0, "V0");
        break;
    case 2:
        inputVectorRandom(V0, "V0");
        break;
    case 3: {
        std::string filename;
        std::cout << "Введите имя файла: ";
        std::cin >> filename;
        inputVectorFromFile(V0, filename);
        break;
    }
    default:
        std::cout << "Ошибка" << std::endl;
        return 1;
    }

    if (V0.empty()) {
        std::cout << "Ошибка" << std::endl;
        return 1;
    }

    std::cout << "\nВведите количество векторов N: ";
    std::cin >> N;

    if (N <= 0) {
        std::cout << "Ошибка" << std::endl;
        return 1;
    }

    for (int i = 1; i <= N; i++) {
        std::vector<int> Vi;
        std::string name = "V" + std::to_string(i);

        std::cout << "\nВвод данных для вектора " << name << ":\n";
        std::cout << "1 - с клавиатуры\n";
        std::cout << "2 - случайными числами\n";
        std::cout << "3 - из файла\n";
        std::cout << "Ваш выбор: ";
        std::cin >> choice;

        switch (choice) {
        case 1:
            inputVectorFromKeyboard(Vi, name);
            break;
        case 2:
            inputVectorRandom(Vi, name);
            break;
        case 3: {
            std::string filename;
            std::cout << "Введите имя файла: ";
            std::cin >> filename;
            inputVectorFromFile(Vi, filename);
            break;
        }
        default:
            std::cout << "Ошибка" << std::endl;
            return 1;
        }

        vectors.push_back(Vi);
    }

    std::cout << "\nИсходные данные:\n";
    printVector(V0, "V0");
    for (int i = 0; i < N; i++) {
        printVector(vectors[i], "V" + std::to_string(i + 1));
    }

    std::multiset<int> setV0(V0.begin(), V0.end());

    int count = 0;

    for (int i = 0; i < N; i++) {
        std::multiset<int> setVi(vectors[i].begin(), vectors[i].end());

        if (std::includes(setVi.begin(), setVi.end(), setV0.begin(), setV0.end())) {
            count++;
            std::cout << "Вектор V" << i + 1 << " содержит все элементы V0" << std::endl;
        }
    }

    std::cout << "\nКоличество векторов, содержащих все элементы V0: " << count << std::endl;
}
