#include "employee.h"
#include <cmath>
#include <iomanip>
#include <stdexcept>
#include <utility>

std::size_t Employee::live_count_ = 0;

Employee::Employee(double salary) : Employee("", "", salary) {}

Employee::Employee(std::string name, std::string department, double salary)
        : name_(std::move(name)), department_(std::move(department)), salary_(salary) {
    if (!std::isfinite(salary_) || salary_ < 0) {
        throw std::invalid_argument("Зарплата должна быть конечным неотрицательным числом");
    }
    ++live_count_;
}

Employee::Employee(const Employee& other)
        : name_(other.name_), department_(other.department_), salary_(other.salary_) {
    ++live_count_;
}

Employee::Employee(Employee&& other) noexcept
        : name_(std::move(other.name_)), department_(std::move(other.department_)),
          salary_(other.salary_) {
    ++live_count_;
}

Employee::~Employee() {
    --live_count_;
}

const std::string& Employee::name() const {
    return name_;
}

const std::string& Employee::department() const {
    return department_;
}

double Employee::salary() const {
    return salary_;
}

std::size_t Employee::live_count() {
    return live_count_;
}

bool Employee::operator<(const Employee& other) const {
    return salary_ < other.salary_;
}

bool Employee::operator==(const Employee& other) const {
    return !(*this < other) && !(other < *this);
}

std::ostream& operator<<(std::ostream& out, const Employee& employee) {
    std::ios::fmtflags flags = out.flags();
    std::streamsize precision = out.precision();

    out << employee.name() << ' ' << employee.department() << ' '
        << std::defaultfloat << std::setprecision(6) << employee.salary();

    out.flags(flags);
    out.precision(precision);
    return out;
}
