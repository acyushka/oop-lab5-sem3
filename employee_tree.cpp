#include "employee_tree.h"
#include <algorithm>
#include <utility>

struct EmployeeTree::Node final {
    explicit Node(const Employee& value) : employee(std::make_shared<const Employee>(value)) {}

    std::shared_ptr<const Employee> employee;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;
};

EmployeeTree::EmployeeTree() : root_(nullptr), size_(0) {}

EmployeeTree::EmployeeTree(EmployeeTree&& other) noexcept
        : root_(std::move(other.root_)), size_(other.size_) {
    other.size_ = 0;
}

EmployeeTree& EmployeeTree::operator=(EmployeeTree&& other) noexcept {
    if (this != &other) {
        root_ = std::move(other.root_);
        size_ = other.size_;
        other.size_ = 0;
    }
    return *this;
}

EmployeeTree::~EmployeeTree() = default;

// ================= Вставка, поиск и удаление =================

std::unique_ptr<EmployeeTree::Node>& EmployeeTree::find_link(const Employee& key) {
    std::unique_ptr<Node>* link = &root_;
    while (*link) {
        Node& node = **link;
        if (key == *node.employee) {
            break;
        }
        link = key < *node.employee ? &node.left : &node.right;
    }
    return *link;
}

bool EmployeeTree::insert(const Employee& employee) {
    std::unique_ptr<Node>& link = find_link(employee);
    if (link) {
        return false;
    }
    link = std::make_unique<Node>(employee);
    ++size_;
    return true;
}

std::weak_ptr<const Employee> EmployeeTree::find(const Employee& key) const {
    const Node* node = root_.get();
    while (node) {
        if (key == *node->employee) {
            return node->employee;
        }
        if (key < *node->employee) {
            node = node->left.get();
        } else {
            node = node->right.get();
        }
    }
    return {};
}

bool EmployeeTree::remove(const Employee& key) {
    std::unique_ptr<Node>& link = find_link(key);
    if (!link) {
        return false;
    }

    if (!link->left || !link->right) {
        // Узел должен жить до переноса его ребёнка на освободившееся место.
        std::unique_ptr<Node> removed = std::move(link);
        link = removed->left ? std::move(removed->left) : std::move(removed->right);
    } else {
        // Преемник — левый край правого поддерева.
        std::unique_ptr<Node>* successor_link = &link->right;
        while ((*successor_link)->left) {
            successor_link = &(*successor_link)->left;
        }
        std::unique_ptr<Node> successor = std::move(*successor_link);
        link->employee = std::move(successor->employee);
        *successor_link = std::move(successor->right);
    }

    --size_;
    return true;
}

// ================= Высота и обходы =================

std::size_t EmployeeTree::size() const {
    return size_;
}

std::size_t EmployeeTree::height(const Node* node) {
    if (!node) {
        return 0;
    }
    return 1 + std::max(height(node->left.get()), height(node->right.get()));
}

std::size_t EmployeeTree::height() const {
    return height(root_.get());
}

void EmployeeTree::print(const Node* node, std::ostream& out, bool reverse) {
    if (!node) {
        return;
    }
    const Node* first = reverse ? node->right.get() : node->left.get();
    const Node* second = reverse ? node->left.get() : node->right.get();
    print(first, out, reverse);
    out << *node->employee << '\n';
    print(second, out, reverse);
}

void EmployeeTree::print_in_order(std::ostream& out) const {
    print(root_.get(), out, false);
}

void EmployeeTree::print_reverse(std::ostream& out) const {
    print(root_.get(), out, true);
}

void EmployeeTree::collect(const Node* node, const EmployeeSelector& selector,
                           EmployeeSelection& result) {
    if (!node) {
        return;
    }
    collect(node->left.get(), selector, result);
    if (selector.matches(*node->employee)) {
        result.add(node->employee);
    }
    collect(node->right.get(), selector, result);
}

EmployeeSelection EmployeeTree::select(const EmployeeSelector& selector) const {
    EmployeeSelection result;
    collect(root_.get(), selector, result);
    return result;
}
