// Complex Example 6: Complex Multi-Key Sorting
// Covers advanced sorting with a multi-criteria comparator, filtering, and locating elements using array methods.

const employees = [
    { id: 1, name: "Alice", department: "Engineering", salary: 95000, hireDate: "2020-03-15" },
    { id: 2, name: "Bob", department: "Design", salary: 80000, hireDate: "2021-06-01" },
    { id: 3, name: "Charlie", department: "Engineering", salary: 110000, hireDate: "2019-01-10" },
    { id: 4, name: "Diana", department: "Marketing", salary: 75000, hireDate: "2022-11-20" },
    { id: 5, name: "Evan", department: "Engineering", salary: 95000, hireDate: "2021-02-15" },
    { id: 6, name: "Fiona", department: "Design", salary: 85000, hireDate: "2020-08-01" }
];

console.log("Original Employee List:");
console.log(employees);

// Sort employees by:
// 1. Department (Alphabetical)
// 2. Salary (Descending)
// 3. Hire Date (Ascending)
const sortedEmployees = [...employees].sort((a, b) => {
    // 1. Compare department
    if (a.department !== b.department) {
        return a.department.localeCompare(b.department);
    }
    // 2. Compare salary (descending)
    if (b.salary !== a.salary) {
        return b.salary - a.salary;
    }
    // 3. Compare hire date (ascending)
    return new Date(a.hireDate) - new Date(b.hireDate);
});

console.log("\nEmployees sorted by Department -> Salary (Desc) -> Hire Date:");
console.log(sortedEmployees);

// Find high-earning Engineers
const highEarners = employees
    .filter(emp => emp.department === "Engineering" && emp.salary >= 95000)
    .map(emp => emp.name);

console.log("\nHigh-earning Engineers:", highEarners);

// Find first employee hired after 2021
const lateHired = employees.find(emp => new Date(emp.hireDate) > new Date("2021-12-31"));
console.log("\nFirst Employee hired after 2021:", lateHired ? lateHired.name : "None");
