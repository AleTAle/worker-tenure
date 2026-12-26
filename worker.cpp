#include "worker.hpp"
#include <ctime>
#include <stdexcept>
#include <utility>

int currentYear() {
    auto now = std::time(nullptr);
    auto date = std::localtime(&now);
    if (!date) throw std::runtime_error("Не удалось определить год");
    return date->tm_year + 1900;
}

static std::string trimmed(const std::string& s) {
    auto start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) throw std::invalid_argument("Пустое поле");
    return s.substr(start, s.find_last_not_of(" \t\r\n") - start + 1);
}

WORKER::WORKER() : WORKER("Неизвестный Н. Н.", "Не указана", currentYear()) {}
WORKER::WORKER(std::string n, std::string p, int y)
    : WORKER(std::move(n), std::move(p), 0, y) {}
WORKER::WORKER(std::string n, std::string p, long long s, int y) {
    setName(std::move(n));
    setPosition(std::move(p));
    setSalary(s);
    setYear(y);
}
void WORKER::setName(std::string n) {
    n = trimmed(n);
    if (n.find_first_of(" \t") == std::string::npos)
        throw std::invalid_argument("После фамилии укажите инициалы через пробел");
    name_ = std::move(n);
}
void WORKER::setPosition(std::string p) { position_ = trimmed(p); }
void WORKER::setSalary(long long s) {
    if (s < 0) throw std::invalid_argument("Отрицательная зарплата");
    salary_ = s;
}
void WORKER::setYear(int y) {
    if (y < 1 || y > currentYear()) throw std::invalid_argument("Некорректный год приёма");
    year_ = y;
}
std::string WORKER::surname() const { return name_.substr(0, name_.find_first_of(" \t")); }
int WORKER::tenure(int asOf) const {
    if (asOf < year_) throw std::invalid_argument("Расчётный год раньше приёма");
    return asOf - year_;
}
std::string WORKER::display() const {
    return name_ + " | " + position_ + " | " + std::to_string(salary_) +
        " руб. | " + std::to_string(year_);
}
std::vector<std::string> selectNames(const std::vector<WORKER>& staff, int threshold, int asOf) {
    if (threshold < 0) throw std::invalid_argument("Отрицательный порог");
    std::vector<std::string> names;
    for (const auto& w : staff)
        if (w.tenure(asOf) > threshold) names.push_back(w.surname());
    return names;
}
