#pragma once
#include <string>
#include "employee.h"

class EmployeeSelector {
public:
    virtual ~EmployeeSelector() = default;
    virtual bool matches(const Employee& employee) const = 0;
};

class DepartmentSelector : public EmployeeSelector {
public:
    explicit DepartmentSelector(std::string department);
    bool matches(const Employee& employee) const override;

private:
    std::string department_;
};

class AllEmployeesSelector : public EmployeeSelector {
public:
    bool matches(const Employee& employee) const override;
};
