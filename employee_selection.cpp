#include "employee_selection.h"
#include <stdexcept>
#include <utility>

// ================= Правило пяти =================

EmployeeSelection::EmployeeSelection() : data_(nullptr), size_(0), capacity_(0) {}

EmployeeSelection::EmployeeSelection(const EmployeeSelection& other)
        : data_(nullptr), size_(other.size_), capacity_(other.capacity_) {
    if (capacity_ > 0) {
        data_ = std::make_unique<std::weak_ptr<const Employee>[]>(capacity_);
        for (std::size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }
}

EmployeeSelection::EmployeeSelection(EmployeeSelection&& other) noexcept
        : data_(std::move(other.data_)), size_(other.size_), capacity_(other.capacity_) {
    other.size_ = 0;
    other.capacity_ = 0;
}

EmployeeSelection& EmployeeSelection::operator=(const EmployeeSelection& other) {
    if (this != &other) {
        EmployeeSelection copy(other);
        swap(copy);
    }
    return *this;
}

EmployeeSelection& EmployeeSelection::operator=(EmployeeSelection&& other) noexcept {
    if (this != &other) {
        data_ = std::move(other.data_);
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

EmployeeSelection::~EmployeeSelection() = default;

void EmployeeSelection::swap(EmployeeSelection& other) noexcept {
    data_.swap(other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

// ================= Динамический массив =================

void EmployeeSelection::grow() {
    std::size_t new_capacity = (capacity_ == 0) ? 1 : capacity_ * 2;
    auto new_data = std::make_unique<std::weak_ptr<const Employee>[]>(new_capacity);

    for (std::size_t i = 0; i < size_; ++i) {
        new_data[i] = std::move(data_[i]);
    }
    data_ = std::move(new_data);
    capacity_ = new_capacity;
}

void EmployeeSelection::add(const std::weak_ptr<const Employee>& employee) {
    if (size_ == capacity_) {
        grow();
    }
    data_[size_] = employee;
    ++size_;
}

std::size_t EmployeeSelection::size() const {
    return size_;
}

std::size_t EmployeeSelection::capacity() const {
    return capacity_;
}

bool EmployeeSelection::empty() const {
    return size_ == 0;
}

std::weak_ptr<const Employee> EmployeeSelection::operator[](std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Индекс за пределами выборки");
    }
    return data_[index];
}

std::ostream& operator<<(std::ostream& out, const EmployeeSelection& selection) {
    out << "Размер выборки: " << selection.size() << '\n';
    for (std::size_t i = 0; i < selection.size(); ++i) {
        if (auto employee = selection[i].lock()) {
            out << *employee << '\n';
        } else {
            out << "[ссылка истекла]\n";
        }
    }
    return out;
}
