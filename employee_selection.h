#pragma once
#include <cstddef>
#include <memory>
#include <ostream>
#include "employee.h"

class EmployeeSelection final {
public:
    // ---- Правило пяти ----
    EmployeeSelection();
    EmployeeSelection(const EmployeeSelection& other);
    EmployeeSelection(EmployeeSelection&& other) noexcept;
    EmployeeSelection& operator=(const EmployeeSelection& other);
    EmployeeSelection& operator=(EmployeeSelection&& other) noexcept;
    ~EmployeeSelection();

    void add(const std::weak_ptr<const Employee>& employee);
    std::size_t size() const;
    std::size_t capacity() const;
    bool empty() const;
    std::weak_ptr<const Employee> operator[](std::size_t index) const;

private:
    std::unique_ptr<std::weak_ptr<const Employee>[]> data_;
    std::size_t size_;
    std::size_t capacity_;

    void swap(EmployeeSelection& other) noexcept;
    void grow();
};

std::ostream& operator<<(std::ostream& out, const EmployeeSelection& selection);
