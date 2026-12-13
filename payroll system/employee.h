#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <string>
#include <vector>

const int MAX_EMPLOYEES = 100;

// Institute departments
enum Department {
    DEPT_CS = 0,
    DEPT_IT,
    DEPT_AI,
    DEPT_EE,
    DEPT_BA,
    DEPT_ADMIN,
    DEPT_COUNT
};

// Increment calculation modes
enum IncrementType {
    INC_PERCENTAGE = 0,
    INC_FIXED_AMOUNT = 1
};

// Single salary increment history entry
struct IncrementRecord {
    std::string dateLabel;
    IncrementType type = INC_PERCENTAGE;
    double value = 0.0;
    double previousSalary = 0.0;
    double newSalary = 0.0;
};

// Array of pointers holding department display names
extern const char* DEPT_NAMES[DEPT_COUNT];

// Safe department name lookup
const char* getDepartmentName(Department dept);

// Single structure storing employee profile, attendance, payroll, and increment history
struct Employee {
    int id = 0;
    std::string name;
    std::string contact;
    Department department = DEPT_CS;
    std::string designation;
    double basicSalary = 0.0;

    // Attendance fields
    int presentDays = 0;
    int absentDays = 0;

    // Payroll fields
    double allowancePercent = 0.0;
    double houseAllowance = 0.0;
    double medicalAllowance = 0.0;
    double bonus = 0.0;
    double deductionPercent = 0.0;
    double otherDeductions = 0.0;
    double annualTax = 0.0;
    double monthlyTax = 0.0;
    double grossSalary = 0.0;
    double netSalary = 0.0;

    // Salary increment audit trail
    std::vector<IncrementRecord> incrementHistory;
};

// Employee and attendance management functions
bool addEmployee(Employee list[], int& count, const Employee& newEmp);
bool updateEmployee(Employee list[], int count, int originalId, const Employee& updatedEmp);
void viewEmployees(Employee list[], int count, int filterDept, Employee* outPtrs[], int& outCount);
Employee* searchEmployee(Employee list[], int count, int id, const std::string& nameQuery);
bool deleteEmployee(Employee list[], int& count, int id);
bool manageAttendance(Employee* emp, int presentDays, int absentDays);

#endif
