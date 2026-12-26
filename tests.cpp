#include "worker.hpp"
#include <iostream>
#include <stdexcept>
int total = 0;
void check(bool ok, const char* test) {
    if (!ok) throw std::runtime_error(test);
    std::cout << ++total << " OK " << test << '\n';
}
template<class F> bool rejects(F fn) {
    try { fn(); } catch (const std::invalid_argument&) { return true; }
    return false;
}
int main() {
    WORKER a;
    check(a.year() == currentYear() && a.salary() == 0, "defaults");
    WORKER b("Левина М. С.", "Методист", 2021);
    check(b.salary() == 0 && b.tenure(2026) == 5, "short constructor");
    WORKER c(" Орлов-Петров И. В. ", "Преподаватель", 85000, 2019);
    check(c.display() == "Орлов-Петров И. В. | Преподаватель | 85000 руб. | 2019", "display");
    a.setName("Макаров С. П."); a.setPosition("Инженер"); a.setSalary(70000); a.setYear(2024);
    check(a.position() == "Инженер" && a.name() == "Макаров С. П." &&
          a.salary() == 70000 && a.year() == 2024, "setters");
    check(selectNames({a,b,c},5,2026) == std::vector<std::string>{"Орлов-Петров"}, "strict threshold");
    check(selectNames({a,b,c},7,2026).empty(), "no matches");
    check(selectNames({},0,2026).empty(), "empty list");
    check(selectNames({b,c,b},0,2026).size() == 3, "duplicates retained");
    check(rejects([&]{ a.setYear(currentYear()+1); }) && a.year()==2024, "future year");
    check(rejects([&]{ a.setSalary(-1); }) && a.salary()==70000, "negative salary");
    check(rejects([&]{ a.setPosition("  "); }), "empty position");
    check(rejects([&]{ a.setName("Макаров"); }), "missing initials");
    check(rejects([&]{ a.tenure(2020); }), "invalid reference year");
    check(rejects([]{ selectNames({},-1,2026); }), "negative threshold");
    a.setName("Де Лука А.Б.");
    check(a.surname() == "Де Лука", "compound surname");
    check(rejects([&]{ a.setName("Орлов 123"); }) && a.surname()=="Де Лука", "numeric initials");
    a.setName("Ёлкин Ё.");
    check(a.surname() == "Ёлкин", "one initial");
    a.setName("Van Dyke A. B.");
    check(a.surname() == "Van Dyke", "Latin initials");
    check(rejects([&]{ a.setName("А.Б."); }), "missing surname");
}
