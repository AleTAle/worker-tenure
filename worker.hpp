#pragma once
#include <string>
#include <vector>

class WORKER {
    std::string name_, position_;
    long long salary_ = 0;
    int year_ = 0;
public:
    WORKER();
    WORKER(std::string name, std::string position, int year);
    WORKER(std::string name, std::string position, long long salary, int year);
    ~WORKER() = default;

    void setName(std::string name);
    void setPosition(std::string position);
    void setSalary(long long rubles);
    void setYear(int year);
    const std::string& name() const { return name_; }
    const std::string& position() const { return position_; }
    long long salary() const { return salary_; }
    int year() const { return year_; }
    std::string surname() const;
    int tenure(int asOf) const;
    std::string display() const;
};

int currentYear();
std::vector<std::string> selectNames(const std::vector<WORKER>& staff, int threshold, int asOf);
