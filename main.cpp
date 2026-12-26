#include "worker.hpp"
#include <iostream>
#include <sstream>
#include <stdexcept>

std::string line(const char* label) {
    std::cout << label;
    std::string s;
    if (!std::getline(std::cin, s)) throw std::runtime_error("Ввод прерван");
    return s;
}
int number(const char* label, int low, int high) {
    for (;;) {
        std::istringstream input(line(label));
        int x;
        char extra;
        if ((input >> x) && !(input >> extra) && low <= x && x <= high) return x;
        std::cout << "Введите целое число от " << low << " до " << high << ".\n";
    }
}
int main() try {
    const int year = currentYear();
    std::cout << "Стаж сотрудников. Расчётный год " << year << '\n';
    const int count = number("Количество работников: ", 0, 100000);
    std::vector<WORKER> staff;
    staff.reserve(count);
    while (staff.size() < static_cast<size_t>(count)) {
        std::cout << "\nРаботник " << staff.size() + 1 << '\n';
        try {
            WORKER w;
            w.setName(line("Фамилия и инициалы (Орлов И. В.): "));
            w.setPosition(line("Должность: "));
            w.setSalary(number("Зарплата в рублях: ", 0, 2147483647));
            w.setYear(number("Год приёма: ", 1, year));
            staff.push_back(w);
        } catch (const std::invalid_argument& error) {
            std::cout << error.what() << ". Повторите запись.\n";
        }
    }
    int threshold = number("Порог стажа в годах: ", 0, 2147483647);
    auto names = selectNames(staff, threshold, year);
    std::cout << "\nСтаж строго больше " << threshold << " лет:\n";
    if (names.empty()) std::cout << "Таких работников нет.\n";
    for (const auto& name : names) std::cout << name << '\n';
    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
