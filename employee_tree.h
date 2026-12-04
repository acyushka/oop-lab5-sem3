#pragma once
#include <cstddef>
#include <memory>
#include <ostream>
#include "employee.h"
#include "employee_selection.h"
#include "employee_selector.h"

class EmployeeTree final {
public:
    EmployeeTree();
    EmployeeTree(const EmployeeTree& other) = delete;
    EmployeeTree& operator=(const EmployeeTree& other) = delete;
    EmployeeTree(EmployeeTree&& other) noexcept;
    EmployeeTree& operator=(EmployeeTree&& other) noexcept;
    ~EmployeeTree();

    bool insert(const Employee& employee);
    std::weak_ptr<const Employee> find(const Employee& key) const;
    bool remove(const Employee& key);
    std::size_t size() const;
    std::size_t height() const;

    void print_in_order(std::ostream& out) const;
    void print_reverse(std::ostream& out) const;
    EmployeeSelection select(const EmployeeSelector& selector) const;

private:
    struct Node;
    std::unique_ptr<Node> root_;
    std::size_t size_;

    std::unique_ptr<Node>& find_link(const Employee& key);
    static std::size_t height(const Node* node);
    static void print(const Node* node, std::ostream& out, bool reverse);
    static void collect(const Node* node, const EmployeeSelector& selector,
                        EmployeeSelection& result);
};
