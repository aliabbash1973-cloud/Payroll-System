#include "payroll.h"
#include <algorithm>
#include <cmath>
#include <ctime>
#include <iomanip>
#include <sstream>

std::string formatPlainDecimal(double amount) {
    if (!std::isfinite(amount)) {
        amount = 0.0;
    }
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << amount;
    return oss.str();
}

std::string formatCurrency(double amount) {
    if (!std::isfinite(amount)) {
        amount = 0.0;
    }
    bool negative = (amount < -0.005);
    double absVal = std::fabs(amount);

    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << absVal;
    std::string raw = oss.str();

    size_t dotPos = raw.find('.');
    std::string intPart = (dotPos == std::string::npos) ? raw : raw.substr(0, dotPos);
    std::string decPart = (dotPos == std::string::npos) ? ".00" : raw.substr(dotPos);

    std::string grouped;
    int count = 0;
    for (int i = static_cast<int>(intPart.size()) - 1; i >= 0; --i) {
        if (count > 0 && count % 3 == 0) {
            grouped.push_back(',');
        }
        grouped.push_back(intPart[static_cast<size_t>(i)]);
        count++;
    }
    std::reverse(grouped.begin(), grouped.end());

    return std::string(negative ? "-Rs. " : "Rs. ") + grouped + decPart;
}

std::string getCurrentDateLabel() {
    std::time_t now = std::time(nullptr);
    std::tm localTm = {};
    if (localtime_s(&localTm, &now) != 0) {
        return "2026-01-01";
    }
    char buf[32] = {};
    std::strftime(buf, sizeof(buf), "%Y-%m-%d", &localTm);
    return std::string(buf);
}

// Pakistan Salaried-Individual Tax Slabs (Tax Year 2026-27 / Finance Act 2026)
double calculateTax(double annualIncome) {
    if (!std::isfinite(annualIncome) || annualIncome <= 600000.0) {
        return 0.0;
    } else if (annualIncome <= 1200000.0) {
        return (annualIncome - 600000.0) * 0.01;
    } else if (annualIncome <= 2200000.0) {
        return 6000.0 + (annualIncome - 1200000.0) * 0.11;
    } else if (annualIncome <= 3200000.0) {
        return 116000.0 + (annualIncome - 2200000.0) * 0.20;
    } else if (annualIncome <= 4100000.0) {
        return 316000.0 + (annualIncome - 3200000.0) * 0.25;
    } else if (annualIncome <= 5600000.0) {
        return 541000.0 + (annualIncome - 4100000.0) * 0.29;
    } else if (annualIncome <= 7000000.0) {
        return 976000.0 + (annualIncome - 5600000.0) * 0.32;
    } else {
        return 1424000.0 + (annualIncome - 7000000.0) * 0.35;
    }
}

double getPercentAllowanceAmount(const Employee& emp) {
    return emp.basicSalary * (emp.allowancePercent / 100.0);
}

double getTotalAllowances(const Employee& emp) {
    return getPercentAllowanceAmount(emp) + emp.houseAllowance + emp.medicalAllowance + emp.bonus;
}

double getPercentDeductionAmount(const Employee& emp) {
    return emp.basicSalary * (emp.deductionPercent / 100.0);
}

double getTotalDeductions(const Employee& emp) {
    return emp.monthlyTax + getPercentDeductionAmount(emp) + emp.otherDeductions;
}

void recalculateEmployeePayroll(Employee& emp) {
    double totalAllowances = getTotalAllowances(emp);
    emp.grossSalary = emp.basicSalary + totalAllowances;

    emp.annualTax = calculateTax(emp.grossSalary * 12.0);
    emp.monthlyTax = emp.annualTax / 12.0;

    double totalDed = getTotalDeductions(emp);
    emp.netSalary = emp.grossSalary - totalDed;
}

void calculateSalary(Employee& emp, double houseAllowance, double medicalAllowance, double bonus, double otherDeductions) {
    calculateSalaryFull(emp, emp.allowancePercent, houseAllowance, medicalAllowance, bonus,
                        emp.deductionPercent, otherDeductions);
}

void calculateSalaryFull(Employee& emp, double allowancePercent, double houseAllowance, double medicalAllowance,
                         double bonus, double deductionPercent, double otherDeductions) {
    emp.allowancePercent = allowancePercent;
    emp.houseAllowance = houseAllowance;
    emp.medicalAllowance = medicalAllowance;
    emp.bonus = bonus;
    emp.deductionPercent = deductionPercent;
    emp.otherDeductions = otherDeductions;
    recalculateEmployeePayroll(emp);
}

bool applyIncrement(Employee* emp, IncrementType type, double value, const std::string& label) {
    if (emp == nullptr || !std::isfinite(value) || value <= 0.0) {
        return false;
    }
    if (type == INC_PERCENTAGE && value > 100.0) {
        return false;
    }

    double previousSalary = emp->basicSalary;
    double incrementAmount = (type == INC_PERCENTAGE)
                                 ? (previousSalary * value / 100.0)
                                 : value;
    double newSalary = previousSalary + incrementAmount;
    if (!std::isfinite(newSalary)) {
        return false;
    }

    emp->basicSalary = newSalary;

    IncrementRecord rec;
    rec.dateLabel = label.empty() ? getCurrentDateLabel() : label;
    rec.type = type;
    rec.value = value;
    rec.previousSalary = previousSalary;
    rec.newSalary = newSalary;
    emp->incrementHistory.push_back(rec);

    recalculateEmployeePayroll(*emp);
    return true;
}

bool applyIncrement(Employee* emp, double percentage) {
    return applyIncrement(emp, INC_PERCENTAGE, percentage, getCurrentDateLabel() + " (Annual)");
}

int applyDepartmentIncrement(Employee list[], int count, int deptFilter, IncrementType type,
                               double value, const std::string& label) {
    int applied = 0;
    for (int i = 0; i < count; i++) {
        if (deptFilter == -1 || static_cast<int>(list[i].department) == deptFilter) {
            if (applyIncrement(&list[i], type, value, label)) {
                applied++;
            }
        }
    }
    return applied;
}

bool promoteEmployee(Employee* emp, const std::string& newDesignation, double salaryRaise) {
    if (emp == nullptr || newDesignation.empty() || !std::isfinite(salaryRaise) || salaryRaise < 0.0) {
        return false;
    }

    emp->designation = newDesignation;
    if (salaryRaise > 0.0) {
        double prev = emp->basicSalary;
        emp->basicSalary += salaryRaise;
        IncrementRecord rec;
        rec.dateLabel = getCurrentDateLabel() + " (Promotion: " + newDesignation + ")";
        rec.type = INC_FIXED_AMOUNT;
        rec.value = salaryRaise;
        rec.previousSalary = prev;
        rec.newSalary = emp->basicSalary;
        emp->incrementHistory.push_back(rec);
    }

    recalculateEmployeePayroll(*emp);
    return true;
}

std::string generateSalarySlip(const Employee& emp) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2);

    double pctAllowAmt = getPercentAllowanceAmount(emp);
    double totalAllow = getTotalAllowances(emp);
    double pctDedAmt = getPercentDeductionAmount(emp);
    double totalDed = getTotalDeductions(emp);

    out << "========================================================\r\n";
    out << "        EDUCATIONAL INSTITUTE PAYROLL SALARY SLIP       \r\n";
    out << "========================================================\r\n";
    out << "Generated Date    : " << getCurrentDateLabel() << "\r\n";
    out << "Employee ID       : " << emp.id << "\r\n";
    out << "Employee Name     : " << emp.name << "\r\n";
    out << "Contact Number    : " << emp.contact << "\r\n";
    out << "Department        : " << getDepartmentName(emp.department) << "\r\n";
    out << "Designation       : " << emp.designation << "\r\n";
    out << "Attendance        : " << emp.presentDays << " Present, "
        << emp.absentDays << " Absent\r\n";
    out << "--------------------------------------------------------\r\n";
    out << "EARNINGS (PKR / Month)\r\n";
    out << "  Basic Salary           : " << formatCurrency(emp.basicSalary) << "\r\n";
    out << "  Allowance (" << std::setw(5) << emp.allowancePercent << "%)    : "
        << formatCurrency(pctAllowAmt) << "\r\n";
    out << "  House / Fixed Allow.   : " << formatCurrency(emp.houseAllowance) << "\r\n";
    out << "  Medical Allowance      : " << formatCurrency(emp.medicalAllowance) << "\r\n";
    out << "  Bonus                  : " << formatCurrency(emp.bonus) << "\r\n";
    out << "  Total Allowances+Bonus : " << formatCurrency(totalAllow) << "\r\n";
    out << "  GROSS SALARY           : " << formatCurrency(emp.grossSalary) << "\r\n";
    out << "--------------------------------------------------------\r\n";
    out << "DEDUCTIONS (Tax Year 2026-27 Slabs)\r\n";
    out << "  Est. Annual Income Tax : " << formatCurrency(emp.annualTax) << "\r\n";
    out << "  Monthly Income Tax     : " << formatCurrency(emp.monthlyTax) << "\r\n";
    out << "  Deduction (" << std::setw(5) << emp.deductionPercent << "%)    : "
        << formatCurrency(pctDedAmt) << "\r\n";
    out << "  Other Fixed Deductions : " << formatCurrency(emp.otherDeductions) << "\r\n";
    out << "  TOTAL DEDUCTIONS       : " << formatCurrency(totalDed) << "\r\n";
    out << "--------------------------------------------------------\r\n";
    out << "INCREMENT / HISTORY NOTE\r\n";
    if (emp.incrementHistory.empty()) {
        out << "  No salary increments recorded yet.\r\n";
    } else {
        const IncrementRecord& latest = emp.incrementHistory.back();
        out << "  Total Increments       : " << emp.incrementHistory.size() << "\r\n";
        out << "  Latest Update          : " << latest.dateLabel << "\r\n";
        if (latest.type == INC_PERCENTAGE) {
            out << "  Increment Applied      : +" << latest.value << "%\r\n";
        } else {
            out << "  Increment Applied      : +" << formatCurrency(latest.value) << "\r\n";
        }
        out << "  Basic Salary Change    : " << formatCurrency(latest.previousSalary)
            << " -> " << formatCurrency(latest.newSalary) << "\r\n";
    }
    out << "--------------------------------------------------------\r\n";
    out << "NET PAYABLE SALARY       : " << formatCurrency(emp.netSalary) << "\r\n";
    out << "========================================================\r\n";

    return out.str();
}

std::string displayReports(const Employee list[], int count, double& totalBasic, double& totalGross, double& totalTax, double& totalNet) {
    totalBasic = 0.0;
    totalGross = 0.0;
    totalTax = 0.0;
    totalNet = 0.0;
    double totalAllowances = 0.0;
    double totalDeductions = 0.0;

    std::ostringstream out;
    out << std::fixed << std::setprecision(2);

    out << "======================================================================================\r\n";
    out << "                          MONTHLY PAYROLL & EXPENSE REPORT                            \r\n";
    out << "======================================================================================\r\n";

    if (count == 0) {
        out << "No employee records available.\r\n";
        return out.str();
    }

    out << std::left
        << std::setw(6) << "ID"
        << std::setw(20) << "Name"
        << std::setw(15) << "Basic"
        << std::setw(14) << "Allowances"
        << std::setw(15) << "Gross"
        << std::setw(14) << "Deductions"
        << std::setw(15) << "Net Pay" << "\r\n";
    out << "--------------------------------------------------------------------------------------\r\n";

    for (int i = 0; i < count; i++) {
        double empAllow = getTotalAllowances(list[i]);
        double empDed = getTotalDeductions(list[i]);

        totalBasic += list[i].basicSalary;
        totalAllowances += empAllow;
        totalGross += list[i].grossSalary;
        totalTax += list[i].monthlyTax;
        totalDeductions += empDed;
        totalNet += list[i].netSalary;

        std::string shortName = list[i].name;
        if (shortName.length() > 18) {
            shortName = shortName.substr(0, 18);
        }

        out << std::left
            << std::setw(6) << list[i].id
            << std::setw(20) << shortName
            << std::setw(15) << formatCurrency(list[i].basicSalary)
            << std::setw(14) << formatCurrency(empAllow)
            << std::setw(15) << formatCurrency(list[i].grossSalary)
            << std::setw(14) << formatCurrency(empDed)
            << std::setw(15) << formatCurrency(list[i].netSalary) << "\r\n";
    }

    out << "--------------------------------------------------------------------------------------\r\n";
    out << "Total Employees         : " << count << "\r\n";
    out << "Total Basic Salaries    : " << formatCurrency(totalBasic) << "\r\n";
    out << "Total Allowances+Bonus  : " << formatCurrency(totalAllowances) << "\r\n";
    out << "Total Gross Expense     : " << formatCurrency(totalGross) << "\r\n";
    out << "Total Monthly Tax       : " << formatCurrency(totalTax) << "\r\n";
    out << "Total All Deductions    : " << formatCurrency(totalDeductions) << "\r\n";
    out << "Total Net Payroll       : " << formatCurrency(totalNet) << "\r\n";
    out << "======================================================================================\r\n";

    return out.str();
}
