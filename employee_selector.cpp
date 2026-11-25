#include "employee_selector.h"
#include <utility>

DepartmentSelector::DepartmentSelector(std::string department)
        : department_(std::move(department)) {}

bool DepartmentSelector::matches(const Employee& employee) const {
    return employee.department() == department_;
}

bool AllEmployeesSelector::matches(const Employee&) const {
    return true;
}
