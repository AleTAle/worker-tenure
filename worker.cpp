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
// Read the dotted initials from the right, preserving spaces inside the surname.
static std::size_t surnameEnd(const std::string& n) {
    auto invalid = std::invalid_argument("Введите фамилию и инициалы, например Орлов И. В.");
    std::size_t end = n.size();
    for (int count = 0; count < 2; ++count) {
        if (!end || n[end - 1] != '.') throw invalid;
        --end;
        if (!end) throw invalid;
        const unsigned char c = n[--end];
        if (c >= 0x80 && end > 0) {
            // UTF-8: Russian letters А–я, Ё and ё.
            const unsigned char lead = n[--end];
            if (!( (lead == 0xd0 && (c == 0x81 || (c >= 0x90 && c <= 0xbf))) ||
                   (lead == 0xd1 && (c == 0x91 || (c >= 0x80 && c <= 0x8f))) ))
                throw invalid;
        } else if (!(('A' <= c && c <= 'Z') || ('a' <= c && c <= 'z'))) {
            throw invalid;
        }
        const auto beforeSpace = end;
        while (end && (n[end - 1] == ' ' || n[end - 1] == '\t')) --end;
        if (end && n[end - 1] == '.' && count == 0) continue;
        if (end == 0 || beforeSpace == end || n.find_first_of("0123456789.") < end)
            throw invalid;
        return end;
    }
    throw invalid;
}
void WORKER::setName(std::string n) {
    n = trimmed(n);
    surnameEnd(n);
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
std::string WORKER::surname() const { return name_.substr(0, surnameEnd(name_)); }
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
