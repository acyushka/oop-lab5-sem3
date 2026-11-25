#include <iostream>
#include "employee_tree.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    EmployeeTree tree;
    tree.insert(Employee("Анна", "ИТ", 80000));
    tree.insert(Employee("Борис", "Финансы", 60000));
    tree.insert(Employee("Вера", "Кадры", 100000));
    tree.insert(Employee("Глеб", "ИТ", 70000));
    tree.insert(Employee("Дина", "ИТ", 90000));
    tree.insert(Employee("Егор", "Финансы", 110000));

    std::cout << "Симметричный обход (" << tree.size() << " записей)\n";
    tree.print_in_order(std::cout);

    DepartmentSelector selector("ИТ");
    EmployeeSelection selection = tree.select(selector);
    std::cout << "\nСотрудники отдела ИТ\n" << selection;

    tree.remove(Employee(80000));
    std::cout << "\nВыборка после удаления сотрудника с зарплатой 80000\n" << selection;

    return 0;
}
