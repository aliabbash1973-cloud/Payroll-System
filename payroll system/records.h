#ifndef RECORDS_H
#define RECORDS_H

#include <string>
#include "employee.h"

// Primary CSV storage filenames
extern const char* EMPLOYEES_CSV_FILE;
extern const char* INCREMENTS_CSV_FILE;

// CSV persistence (with legacy .txt import & sample data fallback)
bool saveData(const Employee list[], int count);
bool loadData(Employee list[], int& count);
void loadSampleRecords(Employee list[], int& count);

// Export formatted text (such as payslips or reports) to a .txt file
bool exportTextFile(const std::wstring& filePath, const std::string& content);

#endif
