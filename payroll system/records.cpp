#include "records.h"
#include "payroll.h"
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <vector>

const char* EMPLOYEES_CSV_FILE = "employees_data.csv";
const char* INCREMENTS_CSV_FILE = "increment_history.csv";

// Helper to escape a CSV field per RFC 4180
static std::string escapeCsvField(const std::string& field) {
    bool needsQuotes = false;
    for (char ch : field) {
        if (ch == ',' || ch == '"' || ch == '\n' || ch == '\r') {
            needsQuotes = true;
            break;
        }
    }
    if (!needsQuotes) {
        return field;
    }

    std::string out = "\"";
    for (char ch : field) {
        if (ch == '"') {
            out += "\"\"";
        } else {
            out.push_back(ch);
        }
    }
    out.push_back('"');
    return out;
}

// Helper to parse a single CSV row into fields
static std::vector<std::string> parseCsvLine(const std::string& line) {
    std::vector<std::string> fields;
    std::string current;
    bool inQuotes = false;

    for (size_t i = 0; i < line.length(); i++) {
        char ch = line[i];
        if (inQuotes) {
            if (ch == '"') {
                if (i + 1 < line.length() && line[i + 1] == '"') {
                    current.push_back('"');
                    i++;
                } else {
                    inQuotes = false;
                }
            } else {
                current.push_back(ch);
            }
        } else {
            if (ch == '"') {
                inQuotes = true;
            } else if (ch == ',') {
                fields.push_back(current);
                current.clear();
            } else if (ch != '\r') {
                current.push_back(ch);
            }
        }
    }
    fields.push_back(current);
    return fields;
}

// Helper to split a pipe-delimited legacy line into an array of strings
static int splitLine(const std::string& line, char delimiter, std::string fields[], int maxFields) {
    int fieldCount = 0;
    std::stringstream ss(line);
    std::string item;

    while (std::getline(ss, item, delimiter) && fieldCount < maxFields) {
        if (!item.empty() && item.back() == '\r') {
            item.pop_back();
        }
        fields[fieldCount] = item;
        fieldCount++;
    }
    return fieldCount;
}

static bool loadLegacyTextFiles(Employee list[], int& count) {
    count = 0;
    std::ifstream empFile("employees.txt");
    if (!empFile.is_open()) {
        return false;
    }

    std::string line;
    std::string fields[10];

    while (std::getline(empFile, line) && count < MAX_EMPLOYEES) {
        if (line.empty()) {
            continue;
        }
        int n = splitLine(line, '|', fields, 10);
        if (n < 6) {
            continue;
        }

        Employee emp;
        try {
            emp.id = std::stoi(fields[0]);
            emp.name = fields[1];
            emp.contact = fields[2];
            int deptIdx = std::stoi(fields[3]);
            if (deptIdx < 0 || deptIdx >= DEPT_COUNT) {
                deptIdx = DEPT_CS;
            }
            emp.department = static_cast<Department>(deptIdx);
            emp.designation = fields[4];
            emp.basicSalary = std::stod(fields[5]);
            if (emp.id <= 0 || !std::isfinite(emp.basicSalary) || emp.basicSalary <= 0.0) {
                continue;
            }
        } catch (...) {
            continue;
        }

        if (searchEmployee(list, count, emp.id, "") != nullptr) {
            continue;
        }

        recalculateEmployeePayroll(emp);
        list[count] = emp;
        count++;
    }
    empFile.close();

    std::ifstream attFile("attendance.txt");
    if (attFile.is_open()) {
        while (std::getline(attFile, line)) {
            if (line.empty()) {
                continue;
            }
            int n = splitLine(line, '|', fields, 10);
            if (n < 3) {
                continue;
            }
            try {
                int id = std::stoi(fields[0]);
                int present = std::stoi(fields[1]);
                int absent = std::stoi(fields[2]);
                Employee* emp = searchEmployee(list, count, id, "");
                if (emp != nullptr) {
                    manageAttendance(emp, present, absent);
                }
            } catch (...) {
                continue;
            }
        }
        attFile.close();
    }

    std::ifstream payFile("payroll.txt");
    if (payFile.is_open()) {
        while (std::getline(payFile, line)) {
            if (line.empty()) {
                continue;
            }
            int n = splitLine(line, '|', fields, 10);
            if (n < 5) {
                continue;
            }
            try {
                int id = std::stoi(fields[0]);
                double house = std::stod(fields[1]);
                double medical = std::stod(fields[2]);
                double bonus = std::stod(fields[3]);
                double otherDed = std::stod(fields[4]);
                Employee* emp = searchEmployee(list, count, id, "");
                if (emp != nullptr && std::isfinite(house) && std::isfinite(medical) &&
                    std::isfinite(bonus) && std::isfinite(otherDed)) {
                    calculateSalary(*emp, house, medical, bonus, otherDed);
                }
            } catch (...) {
                continue;
            }
        }
        payFile.close();
    }

    return count > 0;
}

void loadSampleRecords(Employee list[], int& count) {
    count = 0;

    Employee samples[4];

    samples[0].id = 101;
    samples[0].name = "Dr. Ayesha Khan";
    samples[0].contact = "0300-1234567";
    samples[0].department = DEPT_CS;
    samples[0].designation = "Associate Professor";
    samples[0].basicSalary = 180000.0;
    samples[0].presentDays = 26;
    samples[0].absentDays = 2;
    samples[0].allowancePercent = 10.0;
    samples[0].houseAllowance = 25000.0;
    samples[0].medicalAllowance = 15000.0;
    samples[0].bonus = 10000.0;
    samples[0].deductionPercent = 2.0;
    samples[0].otherDeductions = 0.0;
    samples[0].incrementHistory.push_back(
        IncrementRecord{"2026-07-01 (Annual Review)", INC_PERCENTAGE, 10.0, 163636.36, 180000.0});

    samples[1].id = 102;
    samples[1].name = "Bilal Ahmed";
    samples[1].contact = "0321-7654321";
    samples[1].department = DEPT_AI;
    samples[1].designation = "AI Lecturer";
    samples[1].basicSalary = 95000.0;
    samples[1].presentDays = 27;
    samples[1].absentDays = 1;
    samples[1].allowancePercent = 5.0;
    samples[1].houseAllowance = 15000.0;
    samples[1].medicalAllowance = 8000.0;
    samples[1].bonus = 0.0;
    samples[1].deductionPercent = 1.5;
    samples[1].otherDeductions = 0.0;

    samples[2].id = 103;
    samples[2].name = "Sana Tariq";
    samples[2].contact = "0333-9876543";
    samples[2].department = DEPT_ADMIN;
    samples[2].designation = "Admin Officer";
    samples[2].basicSalary = 65000.0;
    samples[2].presentDays = 25;
    samples[2].absentDays = 3;
    samples[2].allowancePercent = 5.0;
    samples[2].houseAllowance = 10000.0;
    samples[2].medicalAllowance = 5000.0;
    samples[2].bonus = 0.0;
    samples[2].deductionPercent = 0.0;
    samples[2].otherDeductions = 500.0;

    samples[3].id = 104;
    samples[3].name = "Prof. Usman Raza";
    samples[3].contact = "0345-5551122";
    samples[3].department = DEPT_EE;
    samples[3].designation = "Professor";
    samples[3].basicSalary = 150000.0;
    samples[3].presentDays = 28;
    samples[3].absentDays = 0;
    samples[3].allowancePercent = 8.0;
    samples[3].houseAllowance = 20000.0;
    samples[3].medicalAllowance = 10000.0;
    samples[3].bonus = 5000.0;
    samples[3].deductionPercent = 2.0;
    samples[3].otherDeductions = 1000.0;

    for (int i = 0; i < 4 && count < MAX_EMPLOYEES; i++) {
        recalculateEmployeePayroll(samples[i]);
        list[count] = samples[i];
        count++;
    }
}

bool saveData(const Employee list[], int count) {
    std::ofstream empCsv(EMPLOYEES_CSV_FILE);
    std::ofstream incCsv(INCREMENTS_CSV_FILE);

    if (!empCsv.is_open() || !incCsv.is_open()) {
        return false;
    }

    empCsv << "ID,Name,Contact,Department,Designation,BasicSalary,PresentDays,AbsentDays,"
              "AllowancePercent,HouseAllowance,MedicalAllowance,Bonus,DeductionPercent,OtherDeductions\n";
    empCsv << std::fixed << std::setprecision(2);

    incCsv << "EmployeeID,DateLabel,Type,Value,PreviousSalary,NewSalary\n";
    incCsv << std::fixed << std::setprecision(2);

    for (int i = 0; i < count; i++) {
        const Employee& e = list[i];
        empCsv << e.id << ","
               << escapeCsvField(e.name) << ","
               << escapeCsvField(e.contact) << ","
               << static_cast<int>(e.department) << ","
               << escapeCsvField(e.designation) << ","
               << e.basicSalary << ","
               << e.presentDays << ","
               << e.absentDays << ","
               << e.allowancePercent << ","
               << e.houseAllowance << ","
               << e.medicalAllowance << ","
               << e.bonus << ","
               << e.deductionPercent << ","
               << e.otherDeductions << "\n";

        for (const IncrementRecord& rec : e.incrementHistory) {
            incCsv << e.id << ","
                   << escapeCsvField(rec.dateLabel) << ","
                   << (rec.type == INC_PERCENTAGE ? "PERCENT" : "FIXED") << ","
                   << rec.value << ","
                   << rec.previousSalary << ","
                   << rec.newSalary << "\n";
        }
    }

    empCsv.close();
    incCsv.close();
    return true;
}

bool loadData(Employee list[], int& count) {
    count = 0;
    std::ifstream empCsv(EMPLOYEES_CSV_FILE);

    if (!empCsv.is_open()) {
        // Fallback 1: Import legacy .txt files if present
        if (loadLegacyTextFiles(list, count)) {
            saveData(list, count);
            return true;
        }
        // Fallback 2: Seed realistic sample records when no save file exists yet
        loadSampleRecords(list, count);
        saveData(list, count);
        return true;
    }

    std::string line;
    bool isHeader = true;
    while (std::getline(empCsv, line) && count < MAX_EMPLOYEES) {
        if (line.empty()) {
            continue;
        }
        std::vector<std::string> cols = parseCsvLine(line);
        if (isHeader) {
            isHeader = false;
            if (!cols.empty() && cols[0] == "ID") {
                continue;
            }
        }
        if (cols.size() < 14) {
            continue;
        }

        Employee emp;
        try {
            emp.id = std::stoi(cols[0]);
            emp.name = cols[1];
            emp.contact = cols[2];
            int deptIdx = std::stoi(cols[3]);
            if (deptIdx < 0 || deptIdx >= DEPT_COUNT) {
                deptIdx = DEPT_CS;
            }
            emp.department = static_cast<Department>(deptIdx);
            emp.designation = cols[4];
            emp.basicSalary = std::stod(cols[5]);
            emp.presentDays = std::stoi(cols[6]);
            emp.absentDays = std::stoi(cols[7]);
            emp.allowancePercent = std::stod(cols[8]);
            emp.houseAllowance = std::stod(cols[9]);
            emp.medicalAllowance = std::stod(cols[10]);
            emp.bonus = std::stod(cols[11]);
            emp.deductionPercent = std::stod(cols[12]);
            emp.otherDeductions = std::stod(cols[13]);

            if (emp.id <= 0 || !std::isfinite(emp.basicSalary) || emp.basicSalary <= 0.0 ||
                !std::isfinite(emp.allowancePercent) || emp.allowancePercent < 0.0 ||
                !std::isfinite(emp.houseAllowance) || emp.houseAllowance < 0.0 ||
                !std::isfinite(emp.medicalAllowance) || emp.medicalAllowance < 0.0 ||
                !std::isfinite(emp.bonus) || emp.bonus < 0.0 ||
                !std::isfinite(emp.deductionPercent) || emp.deductionPercent < 0.0 ||
                !std::isfinite(emp.otherDeductions) || emp.otherDeductions < 0.0) {
                continue;
            }
            if (emp.presentDays < 0 || emp.absentDays < 0 || (emp.presentDays + emp.absentDays) > 31) {
                emp.presentDays = 0;
                emp.absentDays = 0;
            }
        } catch (...) {
            continue;
        }

        if (searchEmployee(list, count, emp.id, "") != nullptr) {
            continue;
        }

        recalculateEmployeePayroll(emp);
        list[count] = emp;
        count++;
    }
    empCsv.close();

    std::ifstream incCsv(INCREMENTS_CSV_FILE);
    if (incCsv.is_open()) {
        bool incHeader = true;
        while (std::getline(incCsv, line)) {
            if (line.empty()) {
                continue;
            }
            std::vector<std::string> cols = parseCsvLine(line);
            if (incHeader) {
                incHeader = false;
                if (!cols.empty() && cols[0] == "EmployeeID") {
                    continue;
                }
            }
            if (cols.size() < 6) {
                continue;
            }

            try {
                int id = std::stoi(cols[0]);
                Employee* emp = searchEmployee(list, count, id, "");
                if (emp == nullptr) {
                    continue;
                }

                IncrementRecord rec;
                rec.dateLabel = cols[1];
                rec.type = (cols[2] == "FIXED") ? INC_FIXED_AMOUNT : INC_PERCENTAGE;
                rec.value = std::stod(cols[3]);
                rec.previousSalary = std::stod(cols[4]);
                rec.newSalary = std::stod(cols[5]);

                if (std::isfinite(rec.value) && std::isfinite(rec.previousSalary) &&
                    std::isfinite(rec.newSalary) && rec.value > 0.0) {
                    emp->incrementHistory.push_back(rec);
                }
            } catch (...) {
                continue;
            }
        }
        incCsv.close();
    }

    return true;
}

bool exportTextFile(const std::wstring& filePath, const std::string& content) {
    if (filePath.empty()) {
        return false;
    }
    std::ofstream out(std::filesystem::path(filePath), std::ios::binary);
    if (!out.is_open()) {
        return false;
    }
    out.write(content.data(), static_cast<std::streamsize>(content.size()));
    out.close();
    return out.good();
}
