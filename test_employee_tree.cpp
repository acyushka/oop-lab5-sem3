#include <gtest/gtest.h>
#include <iomanip>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <utility>
#include "employee_tree.h"

static void fill_tree(EmployeeTree& tree) {
    tree.insert(Employee("Anna", "IT", 80000));
    tree.insert(Employee("Boris", "Finance", 60000));
    tree.insert(Employee("Vera", "HR", 100000));
    tree.insert(Employee("Gleb", "IT", 70000));
    tree.insert(Employee("Dina", "IT", 90000));
    tree.insert(Employee("Egor", "Finance", 110000));
}

static std::string in_order(const EmployeeTree& tree) {
    std::ostringstream out;
    tree.print_in_order(out);
    return out.str();
}

TEST(EmployeeValue, ComparesOnlySalary) {
    Employee employee("Anna", "IT", 80000);
    EXPECT_TRUE(employee == Employee(80000));
    EXPECT_TRUE(employee == Employee("Boris", "Finance", 80000));
    EXPECT_TRUE(Employee(79999.99) < employee);
    EXPECT_FALSE(employee < Employee(80000));
}

TEST(EmployeeValue, ValidatesSalary) {
    EXPECT_NO_THROW(Employee{0});
    EXPECT_THROW(Employee{-1}, std::invalid_argument);
    EXPECT_THROW(Employee{std::numeric_limits<double>::infinity()}, std::invalid_argument);
    EXPECT_THROW(Employee{std::numeric_limits<double>::quiet_NaN()}, std::invalid_argument);
}

TEST(EmployeeValue, PrintsSixSignificantDigits) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << Employee("Anna", "IT", 12345.6789);
    EXPECT_EQ(out.str(), "Anna IT 12345.7");
    EXPECT_EQ(out.precision(), 2);
}

TEST(EmployeeValue, CountsCopiedAndMovedObjects) {
    EXPECT_EQ(Employee::live_count(), 0u);
    {
        Employee employee("Anna", "IT", 80000);
        Employee copy(employee);
        Employee moved(std::move(copy));
        EXPECT_EQ(Employee::live_count(), 3u);
        EXPECT_EQ(moved.name(), "Anna");
        EXPECT_LE(moved.salary(), 80000.0);
        EXPECT_GE(moved.salary(), 80000.0);
    }
    EXPECT_EQ(Employee::live_count(), 0u);
}

TEST(EmployeeTreeBasics, InsertsAndRejectsDuplicateSalary) {
    EmployeeTree tree;
    EXPECT_EQ(tree.size(), 0u);
    EXPECT_TRUE(tree.insert(Employee("Anna", "IT", 80000)));
    EXPECT_EQ(tree.size(), 1u);
    EXPECT_FALSE(tree.insert(Employee("Boris", "Finance", 80000)));
    EXPECT_EQ(tree.size(), 1u);
    EXPECT_EQ(in_order(tree), "Anna IT 80000\n");
}

TEST(EmployeeTreeBasics, FindsStoredEmployeeBySalary) {
    EmployeeTree tree;
    fill_tree(tree);

    auto found = tree.find(Employee(70000)).lock();
    ASSERT_TRUE(found);
    EXPECT_EQ(found->name(), "Gleb");
    EXPECT_EQ(found->department(), "IT");
    EXPECT_LE(found->salary(), 70000.0);
    EXPECT_GE(found->salary(), 70000.0);
}

TEST(EmployeeTreeBasics, MissingSalaryReturnsEmptyLink) {
    EmployeeTree tree;
    fill_tree(tree);
    EXPECT_TRUE(tree.find(Employee(75000)).expired());
}

TEST(EmployeeTreeBasics, HeightOfEmptyTreeLeafAndSeveralLevels) {
    EmployeeTree tree;
    EXPECT_EQ(tree.height(), 0u);
    tree.insert(Employee("Anna", "IT", 80000));
    EXPECT_EQ(tree.height(), 1u);

    tree.insert(Employee("Boris", "Finance", 60000));
    tree.insert(Employee("Vera", "HR", 100000));
    tree.insert(Employee("Gleb", "IT", 70000));
    EXPECT_EQ(tree.height(), 3u);
}

TEST(EmployeeTreeTraversal, PrintsInAscendingAndDescendingOrder) {
    EmployeeTree tree;
    fill_tree(tree);
    EXPECT_EQ(in_order(tree), "Boris Finance 60000\n"
                              "Gleb IT 70000\n"
                              "Anna IT 80000\n"
                              "Dina IT 90000\n"
                              "Vera HR 100000\n"
                              "Egor Finance 110000\n");

    std::ostringstream out;
    tree.print_reverse(out);
    EXPECT_EQ(out.str(), "Egor Finance 110000\n"
                         "Vera HR 100000\n"
                         "Dina IT 90000\n"
                         "Anna IT 80000\n"
                         "Gleb IT 70000\n"
                         "Boris Finance 60000\n");
}

TEST(EmployeeTreeRemoval, RemovesLeafAndInvalidatesLookup) {
    EmployeeTree tree;
    fill_tree(tree);
    auto found = tree.find(Employee(70000));
    ASSERT_FALSE(found.expired());

    EXPECT_TRUE(tree.remove(Employee(70000)));
    EXPECT_EQ(tree.size(), 5u);
    EXPECT_TRUE(found.expired());
    EXPECT_TRUE(tree.find(Employee(70000)).expired());
    EXPECT_EQ(in_order(tree), "Boris Finance 60000\n"
                              "Anna IT 80000\n"
                              "Dina IT 90000\n"
                              "Vera HR 100000\n"
                              "Egor Finance 110000\n");
}

TEST(EmployeeTreeRemoval, KeepsOnlyRightChild) {
    EmployeeTree tree;
    fill_tree(tree);
    EXPECT_TRUE(tree.remove(Employee(60000)));
    EXPECT_EQ(tree.size(), 5u);
    EXPECT_EQ(in_order(tree), "Gleb IT 70000\n"
                              "Anna IT 80000\n"
                              "Dina IT 90000\n"
                              "Vera HR 100000\n"
                              "Egor Finance 110000\n");
}

TEST(EmployeeTreeRemoval, KeepsOnlyLeftChildAtRoot) {
    EmployeeTree tree;
    tree.insert(Employee("Anna", "IT", 80000));
    tree.insert(Employee("Boris", "Finance", 60000));

    EXPECT_TRUE(tree.remove(Employee(80000)));
    EXPECT_EQ(tree.size(), 1u);
    EXPECT_EQ(tree.height(), 1u);
    EXPECT_EQ(in_order(tree), "Boris Finance 60000\n");
}

TEST(EmployeeTreeRemoval, MovesSuccessorRecordAndKeepsItsRightChild) {
    EmployeeTree tree;
    fill_tree(tree);
    tree.insert(Employee("Zoya", "HR", 95000));
    auto removed = tree.find(Employee(80000));
    auto successor = tree.find(Employee(90000));

    EXPECT_TRUE(tree.remove(Employee(80000)));
    EXPECT_EQ(tree.size(), 6u);
    EXPECT_TRUE(removed.expired());
    ASSERT_FALSE(successor.expired());
    EXPECT_EQ(successor.lock(), tree.find(Employee(90000)).lock());
    EXPECT_EQ(in_order(tree), "Boris Finance 60000\n"
                              "Gleb IT 70000\n"
                              "Dina IT 90000\n"
                              "Zoya HR 95000\n"
                              "Vera HR 100000\n"
                              "Egor Finance 110000\n");
}

TEST(EmployeeTreeRemoval, MissingSalaryKeepsTree) {
    EmployeeTree tree;
    fill_tree(tree);
    std::string before = in_order(tree);

    EXPECT_FALSE(tree.remove(Employee(75000)));
    EXPECT_EQ(tree.size(), 6u);
    EXPECT_EQ(in_order(tree), before);
}

TEST(EmployeeTreeMove, TransfersRecordsAndEmptiesSource) {
    EmployeeTree source;
    fill_tree(source);
    auto observed = source.find(Employee(80000));

    EmployeeTree moved(std::move(source));
    EXPECT_EQ(source.size(), 0u);
    EXPECT_EQ(source.height(), 0u);
    EXPECT_EQ(moved.size(), 6u);
    EXPECT_FALSE(observed.expired());
    EXPECT_TRUE(source.insert(Employee("Igor", "IT", 75000)));

    EmployeeTree target;
    target.insert(Employee("Olga", "HR", 65000));
    auto previous = target.find(Employee(65000));
    target = std::move(moved);
    EXPECT_EQ(moved.size(), 0u);
    EXPECT_EQ(moved.height(), 0u);
    EXPECT_EQ(target.size(), 6u);
    EXPECT_TRUE(previous.expired());
    EXPECT_EQ(observed.lock(), target.find(Employee(80000)).lock());
}

TEST(EmployeeTreeLifetime, FreesOneRecordOnRemovalAndAllOnDestruction) {
    EXPECT_EQ(Employee::live_count(), 0u);
    std::weak_ptr<const Employee> observed;
    {
        EmployeeTree tree;
        fill_tree(tree);
        observed = tree.find(Employee(90000));
        EXPECT_EQ(Employee::live_count(), 6u);

        EXPECT_TRUE(tree.remove(Employee(80000)));
        EXPECT_EQ(Employee::live_count(), 5u);
        EXPECT_FALSE(observed.expired());
    }
    EXPECT_EQ(Employee::live_count(), 0u);
    EXPECT_TRUE(observed.expired());
}

TEST(EmployeeSelectionBasics, SelectsDepartmentInSalaryOrder) {
    EmployeeTree tree;
    fill_tree(tree);
    EmployeeSelection selection = tree.select(DepartmentSelector("IT"));

    EXPECT_EQ(selection.size(), 3u);
    std::ostringstream out;
    out << selection;
    EXPECT_EQ(out.str(), "Размер выборки: 3\n"
                         "Gleb IT 70000\n"
                         "Anna IT 80000\n"
                         "Dina IT 90000\n");
}

TEST(EmployeeSelectionBasics, EmptyTreeAndUnmatchedDepartment) {
    EmployeeTree tree;
    DepartmentSelector selector("Sales");
    EXPECT_TRUE(tree.select(selector).empty());

    fill_tree(tree);
    EmployeeSelection selection = tree.select(selector);
    EXPECT_TRUE(selection.empty());
    EXPECT_EQ(selection.capacity(), 0u);
    EXPECT_THROW(selection[0], std::out_of_range);
}

TEST(EmployeeSelectionBasics, AcceptsDifferentCriteriaWithoutChangingTree) {
    EmployeeTree tree;
    fill_tree(tree);
    const EmployeeTree& view = tree;
    std::string before = in_order(view);
    std::size_t height = view.height();

    EXPECT_EQ(view.select(DepartmentSelector("Finance")).size(), 2u);
    EXPECT_EQ(view.select(AllEmployeesSelector()).size(), 6u);
    EXPECT_EQ(view.size(), 6u);
    EXPECT_EQ(view.height(), height);
    EXPECT_EQ(in_order(view), before);
}

TEST(EmployeeSelectionBasics, DoublesCapacityWhenFull) {
    EmployeeTree tree;
    fill_tree(tree);
    EmployeeSelection selection;
    auto employee = tree.find(Employee(80000));
    EXPECT_EQ(selection.capacity(), 0u);

    selection.add(employee);
    EXPECT_EQ(selection.capacity(), 1u);
    selection.add(employee);
    EXPECT_EQ(selection.capacity(), 2u);
    selection.add(employee);
    EXPECT_EQ(selection.capacity(), 4u);
    selection.add(employee);
    EXPECT_EQ(selection.capacity(), 4u);
    selection.add(employee);
    EXPECT_EQ(selection.capacity(), 8u);
}

TEST(EmployeeSelectionRuleOfFive, CopiesHaveIndependentArrays) {
    EmployeeTree tree;
    fill_tree(tree);
    EmployeeSelection original = tree.select(DepartmentSelector("IT"));
    EmployeeSelection copy(original);
    EmployeeSelection assigned;
    assigned = original;

    copy.add(tree.find(Employee(60000)));
    EXPECT_EQ(original.size(), 3u);
    EXPECT_EQ(assigned.size(), 3u);
    original.add(tree.find(Employee(110000)));
    ASSERT_EQ(copy.size(), 4u);
    ASSERT_FALSE(copy[3].expired());
    const double copied_salary = copy[3].lock()->salary();
    EXPECT_LE(copied_salary, 60000.0);
    EXPECT_GE(copied_salary, 60000.0);

    EXPECT_TRUE(tree.remove(Employee(80000)));
    EXPECT_TRUE(original[1].expired());
    EXPECT_TRUE(copy[1].expired());
    EXPECT_TRUE(assigned[1].expired());
}

TEST(EmployeeSelectionRuleOfFive, MovingEmptiesSourceAndKeepsReferences) {
    EmployeeTree tree;
    fill_tree(tree);
    EmployeeSelection source = tree.select(DepartmentSelector("IT"));
    EmployeeSelection moved(std::move(source));
    EXPECT_TRUE(source.empty());
    EXPECT_EQ(source.capacity(), 0u);
    ASSERT_EQ(moved.size(), 3u);

    EmployeeSelection target = tree.select(AllEmployeesSelector());
    target = std::move(moved);
    EXPECT_TRUE(moved.empty());
    EXPECT_EQ(moved.capacity(), 0u);
    ASSERT_EQ(target.size(), 3u);
    EXPECT_EQ(target.capacity(), 4u);
    EXPECT_EQ(target[0].lock(), tree.find(Employee(70000)).lock());
    EXPECT_EQ(target[1].lock(), tree.find(Employee(80000)).lock());
    EXPECT_EQ(target[2].lock(), tree.find(Employee(90000)).lock());
}

TEST(EmployeeSelectionLifetime, KeepsSizeAndPrintsExpiredLinkAfterRemoval) {
    EmployeeTree tree;
    fill_tree(tree);
    EmployeeSelection selection = tree.select(DepartmentSelector("IT"));
    ASSERT_EQ(selection.size(), 3u);

    EXPECT_TRUE(tree.remove(Employee(80000)));
    EXPECT_EQ(selection.size(), 3u);
    EXPECT_FALSE(selection[1].lock());

    std::ostringstream out;
    out << selection;
    EXPECT_EQ(out.str(), "Размер выборки: 3\n"
                         "Gleb IT 70000\n"
                         "[ссылка истекла]\n"
                         "Dina IT 90000\n");
}
