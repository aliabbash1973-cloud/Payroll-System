#include "employee.h"
#include "payroll.h"
#include <cctype>
#include <cmath>

// Array of pointers for the 6 institute departments
const char* DEPT_NAMES[DEPT_COUNT] = {
    "Computer Science",
    "Information Technology",
    "Artificial Intelligence",
    "Electrical Engineering",
    "Business Administration",
    "Administration"
};

const char* getDepartmentName(Department dept) {
    int idx = static_cast<int>(dept);
    if (idx < 0 || idx >= DEPT_COUNT) {
        return "Unknown";
    }
    return DEPT_NAMES[idx];
}

// Helper to convert a string to lowercase for case-insensitive search
static std::string toLowerText(const std::string& text) {
    std::string result = text;
    for (size_t i = 0; i < result.length(); i++) {
        result[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(result[i])));
    }
    return result;
}

bool addEmployee(Employee list[], int& count, const Employee& newEmp) {
    if (count >= MAX_EMPLOYEES || newEmp.id <= 0 ||
        !std::isfinite(newEmp.basicSalary) || newEmp.basicSalary <= 0.0) {
        return false;
    }

    // Check for duplicate Employee ID
    for (int i = 0; i < count; i++) {
        if (list[i].id == newEmp.id) {
            return false;
        }
    }

    list[count] = newEmp;
    if (static_cast<int>(list[count].department) < 0 || static_cast<int>(list[count].department) >= DEPT_COUNT) {
        list[count].department = DEPT_CS;
    }
    list[count].presentDays = 0;
    list[count].absentDays = 0;

    // Initialize payroll totals based on initial basic salary and allowances/deductions
    recalculateEmployeePayroll(list[count]);
    count++;
    return true;
}

bool updateEmployee(Employee list[], int count, int originalId, const Employee& updatedEmp) {
    if (originalId <= 0 || updatedEmp.id <= 0 ||
        !std::isfinite(updatedEmp.basicSalary) || updatedEmp.basicSalary <= 0.0) {
        return false;
    }

    int targetIdx = -1;
    for (int i = 0; i < count; i++) {
        if (list[i].id == originalId) {
            targetIdx = i;
            break;
        }
    }
    if (targetIdx == -1) {
        return false;
    }

    // Prevent ID collision when ID is changed
    if (updatedEmp.id != originalId) {
        for (int i = 0; i < count; i++) {
            if (i != targetIdx && list[i].id == updatedEmp.id) {
                return false;
            }
        }
    }

    Employee& target = list[targetIdx];
    target.id = updatedEmp.id;
    target.name = updatedEmp.name;
    target.contact = updatedEmp.contact;
    int deptIdx = static_cast<int>(updatedEmp.department);
    target.department = (deptIdx >= 0 && deptIdx < DEPT_COUNT) ? updatedEmp.department : DEPT_CS;
    target.designation = updatedEmp.designation;
    target.basicSalary = updatedEmp.basicSalary;
    target.allowancePercent = updatedEmp.allowancePercent;
    target.houseAllowance = updatedEmp.houseAllowance;
    target.deductionPercent = updatedEmp.deductionPercent;
    target.otherDeductions = updatedEmp.otherDeductions;

    recalculateEmployeePayroll(target);
    return true;
}

void viewEmployees(Employee list[], int count, int filterDept, Employee* outPtrs[], int& outCount) {
    outCount = 0;
    for (int i = 0; i < count; i++) {
        // -1 means show all departments; otherwise match selected department
        if (filterDept == -1 || static_cast<int>(list[i].department) == filterDept) {
            outPtrs[outCount] = &list[i];
            outCount++;
        }
    }
}

Employee* searchEmployee(Employee list[], int count, int id, const std::string& nameQuery) {
    std::string lowerQuery = toLowerText(nameQuery);
    int i = 0;

    // While loop searches by ID or partial employee name
    while (i < count) {
        if (id > 0 && list[i].id == id) {
            return &list[i];
        }
        if (!lowerQuery.empty() && toLowerText(list[i].name).find(lowerQuery) != std::string::npos) {
            return &list[i];
        }
        i++;
    }
    return nullptr;
}

bool deleteEmployee(Employee list[], int& count, int id) {
    int index = -1;
    for (int i = 0; i < count; i++) {
        if (list[i].id == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        return false;
    }

    // Shift remaining elements left to close the gap
    for (int i = index; i < count - 1; i++) {
        list[i] = list[i + 1];
    }
    count--;
    return true;
}

bool manageAttendance(Employee* emp, int presentDays, int absentDays) {
    if (emp == nullptr) {
        return false;
    }
    if (presentDays < 0 || absentDays < 0 || (presentDays + absentDays) > 31) {
        return false;
    }

    emp->presentDays = presentDays;
    emp->absentDays = absentDays;
    return true;
}
