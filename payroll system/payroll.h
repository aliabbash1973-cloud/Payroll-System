#ifndef PAYROLL_H
#define PAYROLL_H

#include <string>
#include "employee.h"

// Currency and date formatting helpers
std::string formatPlainDecimal(double amount);
std::string formatCurrency(double amount);
std::string getCurrentDateLabel();

// Pakistan salaried-individual income tax slabs (Tax Year 2026-27)
double calculateTax(double annualIncome);

// Allowance, deduction, and payroll helpers
double getPercentAllowanceAmount(const Employee& emp);
double getTotalAllowances(const Employee& emp);
double getPercentDeductionAmount(const Employee& emp);
double getTotalDeductions(const Employee& emp);

void recalculateEmployeePayroll(Employee& emp);
void calculateSalary(Employee& emp, double houseAllowance, double medicalAllowance, double bonus, double otherDeductions);
void calculateSalaryFull(Employee& emp, double allowancePercent, double houseAllowance, double medicalAllowance,
                         double bonus, double deductionPercent, double otherDeductions);

// Increment and promotion operations
bool applyIncrement(Employee* emp, IncrementType type, double value, const std::string& label);
bool applyIncrement(Employee* emp, double percentage);
int applyDepartmentIncrement(Employee list[], int count, int deptFilter, IncrementType type,
                               double value, const std::string& label);
bool promoteEmployee(Employee* emp, const std::string& newDesignation, double salaryRaise);

// Salary slip and monthly payroll summary reports
std::string generateSalarySlip(const Employee& emp);
std::string displayReports(const Employee list[], int count, double& totalBasic, double& totalGross, double& totalTax, double& totalNet);

#endif
