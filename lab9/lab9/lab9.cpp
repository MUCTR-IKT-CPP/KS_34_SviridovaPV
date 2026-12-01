// lab9.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <vector>
#include <random>
#include <algorithm>

void print(std::vector<int>& vec) {
    const int vs = vec.size();
    int i = 0;
    for_each(vec.begin(), vec.end(), [&i, &vs](auto el) {
        std::cout << el << ((i++ != vs - 1) ? ", " : "\n");
        });
}

auto createStatisticsLambda(int threshold) {
    return [threshold](int num) {
        return num > threshold;
        };
}

int main()
{
    std::cout << "Hello World!\n";
    setlocale(LC_ALL, "Russian");

    std::vector<int> vec;

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> ind(-100, 100);

    for (int i = 0; i < 20; i++) {
        vec.push_back(ind(gen));
    }
    print(vec);

    std::sort(vec.begin(), vec.end(), [](int a, int b) {
        return a > b;
        });
    print(vec);

    auto pos_ev = std::find_if(vec.begin(), vec.end(), [](int a) {
        return (a > 0) && (a % 2 == 0);
        });
    if (pos_ev != vec.end()) {
        std::cout << "Первый четный положительный элемент: " << *pos_ev << "\n"
            << "Его индекс: " << std::distance(vec.begin(), pos_ev) << "\n";
    }
    else
        std::cout << "Четных положительный элементов не найдено\n";

    auto vs = vec.size();
    int i = 0;
    int pos_count = 0;
    int neg_count = 0;
    std::for_each(vec.begin(), vec.end(), [&pos_count, &neg_count, &i, &vs](auto a) {
        if (a > 0) pos_count++;
        else if (a < 0) neg_count++;
        });
    std::cout << "Положительных: " << pos_count << "\nОтрицательных: " << neg_count << "\n";

    auto greater = createStatisticsLambda(50);

    int greater_count = std::count_if(vec.begin(), vec.end(), greater);
    std::cout << "Чисел больше 50: " << greater_count << "\n";

}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
