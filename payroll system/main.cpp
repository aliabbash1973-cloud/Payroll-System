#ifndef UNICODE
#define UNICODE
#endif

#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

#include "employee.h"
#include "payroll.h"
#include "records.h"

#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "comdlg32.lib")
#pragma comment(linker, "\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

// Navigation sections
enum NavPage {
    PAGE_EMPLOYEES = 0,
    PAGE_DEPARTMENTS,
    PAGE_ATTENDANCE,
    PAGE_PAYROLL,
    PAGE_INCREMENTS,
    PAGE_REPORTS
};

// Control IDs
enum ControlID {
    ID_NAV_EMPLOYEES = 1001,
    ID_NAV_DEPARTMENTS,
    ID_NAV_ATTENDANCE,
    ID_NAV_PAYROLL,
    ID_NAV_INCREMENTS,
    ID_NAV_REPORTS,
    ID_SIDE_SAVE_BTN,
    ID_SIDE_RELOAD_BTN,

    // Employees page
    ID_EMP_ID = 1101,
    ID_EMP_NAME,
    ID_EMP_CONTACT,
    ID_EMP_DEPT,
    ID_EMP_DESIG,
    ID_EMP_BASIC,
    ID_EMP_ALLOW_PCT,
    ID_EMP_HOUSE_ALLOW,
    ID_EMP_DEDUCT_PCT,
    ID_EMP_OTHER_DEDUCT,
    ID_EMP_ADD_BTN,
    ID_EMP_UPDATE_BTN,
    ID_EMP_DEL_BTN,
    ID_EMP_CLEAR_BTN,
    ID_EMP_SLIP_BTN,
    ID_EMP_HIST_BTN,
    ID_EMP_SEARCH_BOX,
    ID_EMP_SEARCH_BTN,
    ID_EMP_SHOWALL_BTN,
    ID_EMP_LIST,

    // Departments page
    ID_DEPT_COMBO = 1201,
    ID_DEPT_FILTER_BTN,
    ID_DEPT_SUMMARY_LBL,
    ID_DEPT_LIST,

    // Attendance page
    ID_ATT_ID = 1301,
    ID_ATT_PRESENT,
    ID_ATT_ABSENT,
    ID_ATT_SAVE_BTN,
    ID_ATT_LIST,

    // Payroll page
    ID_PAY_ID = 1401,
    ID_PAY_BASIC_RO,
    ID_PAY_ALLOW_PCT,
    ID_PAY_HOUSE,
    ID_PAY_MEDICAL,
    ID_PAY_BONUS,
    ID_PAY_DEDUCT_PCT,
    ID_PAY_DEDUCT,
    ID_PAY_CALC_BTN,
    ID_PAY_SLIP_BTN,
    ID_PAY_SUMMARY_LBL,
    ID_PAY_INC_TYPE,
    ID_PAY_INC_VAL,
    ID_PAY_INC_BTN,
    ID_PAY_HIST_BTN,
    ID_PAY_PROM_DESIG,
    ID_PAY_PROM_RAISE,
    ID_PAY_PROM_BTN,
    ID_PAY_LIST,

    // Increments & History page
    ID_INC_TARGET = 1501,
    ID_INC_EMP_ID,
    ID_INC_DEPT_COMBO,
    ID_INC_TYPE_COMBO,
    ID_INC_VALUE,
    ID_INC_LABEL,
    ID_INC_APPLY_BTN,
    ID_INC_FILTER_BTN,
    ID_INC_SHOWALL_BTN,
    ID_INC_SUMMARY_LBL,
    ID_INC_LIST,

    // Reports & Salary Slip page
    ID_REP_ID = 1601,
    ID_REP_SLIP_BTN,
    ID_REP_EXPORT_BTN,
    ID_REP_MONTHLY_BTN,
    ID_REP_OUTPUT
};

// Application state
static Employee g_employees[MAX_EMPLOYEES];
static int g_employeeCount = 0;
static NavPage g_currentPage = PAGE_EMPLOYEES;
static int g_selectedEmpId = -1;
static int g_incHistoryFilterId = -1;
static bool g_lastReportWasMonthly = false;

// Fonts and main window handles
static HFONT g_fontRegular = nullptr;
static HFONT g_fontBold = nullptr;
static HFONT g_fontTitle = nullptr;
static HFONT g_fontMono = nullptr;

static HWND g_pageTitle = nullptr;
static HWND g_statusLabel = nullptr;

// Grouped control arrays for page switching
static HWND g_empControls[48];
static int g_empCtrlCount = 0;
static HWND g_deptControls[24];
static int g_deptCtrlCount = 0;
static HWND g_attControls[24];
static int g_attCtrlCount = 0;
static HWND g_payControls[48];
static int g_payCtrlCount = 0;
static HWND g_incControls[32];
static int g_incCtrlCount = 0;
static HWND g_repControls[24];
static int g_repCtrlCount = 0;

// Key control handles
static HWND hEmpId, hEmpName, hEmpContact, hEmpDept, hEmpDesig, hEmpBasic;
static HWND hEmpAllowPct, hEmpHouseAllow, hEmpDeductPct, hEmpOtherDeduct;
static HWND hEmpSearch, hEmpList;

static HWND hDeptCombo, hDeptSummary, hDeptList;
static HWND hAttId, hAttPresent, hAttAbsent, hAttList;

static HWND hPayId, hPayBasicRo, hPayAllowPct, hPayHouse, hPayMedical, hPayBonus;
static HWND hPayDeductPct, hPayDeduct, hPaySummary;
static HWND hPayIncType, hPayIncVal, hPayPromDesig, hPayPromRaise, hPayList;

static HWND hIncTarget, hIncEmpId, hIncDeptCombo, hIncTypeCombo, hIncValue, hIncLabel;
static HWND hIncSummary, hIncList;

static HWND hRepId, hRepOutput;

// String conversion helpers for Win32 Unicode controls
static std::wstring toWide(const std::string& s) {
    if (s.empty()) return L"";
    int len = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, nullptr, 0);
    std::wstring ws(len - 1, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, &ws[0], len);
    return ws;
}

static std::string toNarrow(const std::wstring& ws) {
    if (ws.empty()) return "";
    int len = WideCharToMultiByte(CP_UTF8, 0, ws.c_str(), -1, nullptr, 0, nullptr, nullptr);
    std::string s(len - 1, '\0');
    WideCharToMultiByte(CP_UTF8, 0, ws.c_str(), -1, &s[0], len, nullptr, nullptr);
    return s;
}

static std::string trimText(const std::string& s) {
    size_t start = 0;
    while (start < s.length() && std::isspace(static_cast<unsigned char>(s[start]))) {
        start++;
    }
    size_t end = s.length();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        end--;
    }
    return s.substr(start, end - start);
}

static std::string getEditText(HWND hEdit) {
    int len = GetWindowTextLengthW(hEdit);
    if (len <= 0) return "";
    std::wstring buf(static_cast<size_t>(len) + 1, L'\0');
    GetWindowTextW(hEdit, &buf[0], len + 1);
    buf.resize(static_cast<size_t>(len));
    return trimText(toNarrow(buf));
}

static std::string getRawEditText(HWND hEdit) {
    int len = GetWindowTextLengthW(hEdit);
    if (len <= 0) return "";
    std::wstring buf(static_cast<size_t>(len) + 1, L'\0');
    GetWindowTextW(hEdit, &buf[0], len + 1);
    buf.resize(static_cast<size_t>(len));
    return toNarrow(buf);
}

static void setEditText(HWND hEdit, const std::string& text) {
    SetWindowTextW(hEdit, toWide(text).c_str());
}

static bool parsePositiveInt(const std::string& text, int& outVal) {
    std::string trimmed = trimText(text);
    if (trimmed.empty()) return false;
    try {
        size_t idx = 0;
        int val = std::stoi(trimmed, &idx);
        if (idx != trimmed.length() || val <= 0) return false;
        outVal = val;
        return true;
    } catch (...) {
        return false;
    }
}

static bool parseNonNegativeInt(const std::string& text, int& outVal) {
    std::string trimmed = trimText(text);
    if (trimmed.empty()) return false;
    try {
        size_t idx = 0;
        int val = std::stoi(trimmed, &idx);
        if (idx != trimmed.length() || val < 0) return false;
        outVal = val;
        return true;
    } catch (...) {
        return false;
    }
}

static bool parseDoubleValue(const std::string& text, double& outVal, bool allowZero) {
    std::string trimmed = trimText(text);
    if (trimmed.empty()) return false;
    try {
        size_t idx = 0;
        double val = std::stod(trimmed, &idx);
        if (idx != trimmed.length() || !std::isfinite(val)) return false;
        if (allowZero ? (val < 0.0) : (val <= 0.0)) return false;
        outVal = val;
        return true;
    } catch (...) {
        return false;
    }
}

static bool isValidContact(const std::string& contact) {
    if (contact.length() < 7 || contact.length() > 20) {
        return false;
    }
    int digitCount = 0;
    for (char ch : contact) {
        if (std::isdigit(static_cast<unsigned char>(ch))) {
            digitCount++;
        } else if (ch != '-' && ch != ' ' && ch != '+' && ch != '(' && ch != ')') {
            return false;
        }
    }
    return digitCount >= 7;
}

static std::string sanitizeFilenamePart(const std::string& s) {
    std::string out;
    for (char ch : s) {
        if (std::isalnum(static_cast<unsigned char>(ch))) {
            out.push_back(ch);
        } else if (ch == ' ' || ch == '-' || ch == '_') {
            out.push_back('_');
        }
    }
    if (out.empty()) out = "Employee";
    return out;
}

static int getNextSuggestedId() {
    int nextId = 101;
    bool exists = false;
    do {
        exists = false;
        for (int i = 0; i < g_employeeCount; i++) {
            if (g_employees[i].id == nextId) {
                exists = true;
                nextId++;
                break;
            }
        }
    } while (exists);
    return nextId;
}

static void addColumn(HWND hList, int colIndex, const wchar_t* title, int width) {
    LVCOLUMNW col = {};
    col.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;
    col.pszText = const_cast<wchar_t*>(title);
    col.cx = width;
    col.iSubItem = colIndex;
    ListView_InsertColumn(hList, colIndex, &col);
}

static void setListCell(HWND hList, int row, int col, const std::string& text) {
    std::wstring w = toWide(text);
    ListView_SetItemText(hList, row, col, const_cast<wchar_t*>(w.c_str()));
}

static int getSelectedRowId(HWND hList) {
    int sel = ListView_GetNextItem(hList, -1, LVNI_SELECTED);
    if (sel == -1) return -1;
    wchar_t buf[32] = {};
    ListView_GetItemText(hList, sel, 0, buf, 32);
    int id = 0;
    if (parsePositiveInt(toNarrow(buf), id)) {
        return id;
    }
    return -1;
}

static HWND makeCtrl(HWND parent, const wchar_t* cls, const wchar_t* text, DWORD style,
                     int x, int y, int w, int h, int id, HFONT font,
                     HWND* groupArr, int* groupCount, int groupCap) {
    HWND ctrl = CreateWindowW(cls, text, WS_CHILD | style, x, y, w, h, parent,
                              reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), nullptr, nullptr);
    SendMessageW(ctrl, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
    if (groupArr != nullptr && groupCount != nullptr && *groupCount < groupCap) {
        groupArr[*groupCount] = ctrl;
        (*groupCount)++;
    }
    return ctrl;
}

static void updateStatusBar() {
    int totalIncrements = 0;
    for (int i = 0; i < g_employeeCount; i++) {
        totalIncrements += static_cast<int>(g_employees[i].incrementHistory.size());
    }
    std::string msg = "Employees: " + std::to_string(g_employeeCount) + " / " + std::to_string(MAX_EMPLOYEES) +
                      "\nIncrements: " + std::to_string(totalIncrements) +
                      "\n\nCSV Storage:\n" + std::string(EMPLOYEES_CSV_FILE) +
                      "\n" + std::string(INCREMENTS_CSV_FILE);
    SetWindowTextW(g_statusLabel, toWide(msg).c_str());
}

static void refreshEmployeeList(const std::string& searchText) {
    ListView_DeleteAllItems(hEmpList);
    int row = 0;

    for (int i = 0; i < g_employeeCount; i++) {
        if (!searchText.empty()) {
            int searchId = 0;
            bool idParsed = parsePositiveInt(searchText, searchId);
            Employee* match = searchEmployee(&g_employees[i], 1, idParsed ? searchId : -1, idParsed ? "" : searchText);
            if (match == nullptr) {
                continue;
            }
        }

        const Employee& e = g_employees[i];
        LVITEMW item = {};
        item.mask = LVIF_TEXT;
        item.iItem = row;
        std::wstring idStr = toWide(std::to_string(e.id));
        item.pszText = const_cast<wchar_t*>(idStr.c_str());
        ListView_InsertItem(hEmpList, &item);

        setListCell(hEmpList, row, 1, e.name);
        setListCell(hEmpList, row, 2, e.contact);
        setListCell(hEmpList, row, 3, getDepartmentName(e.department));
        setListCell(hEmpList, row, 4, e.designation);
        setListCell(hEmpList, row, 5, formatCurrency(e.basicSalary));
        setListCell(hEmpList, row, 6, formatCurrency(getTotalAllowances(e)));
        setListCell(hEmpList, row, 7, formatCurrency(getTotalDeductions(e)));
        setListCell(hEmpList, row, 8, formatCurrency(e.grossSalary));
        setListCell(hEmpList, row, 9, formatCurrency(e.netSalary));
        row++;
    }
}

static void refreshDepartmentList() {
    ListView_DeleteAllItems(hDeptList);
    int sel = static_cast<int>(SendMessageW(hDeptCombo, CB_GETCURSEL, 0, 0));
    int filterDept = (sel <= 0) ? -1 : (sel - 1);

    Employee* matchedPtrs[MAX_EMPLOYEES];
    int matchCount = 0;
    viewEmployees(g_employees, g_employeeCount, filterDept, matchedPtrs, matchCount);

    double deptBasic = 0.0;
    double deptGross = 0.0;
    double deptNet = 0.0;

    for (int i = 0; i < matchCount; i++) {
        Employee* e = matchedPtrs[i];
        deptBasic += e->basicSalary;
        deptGross += e->grossSalary;
        deptNet += e->netSalary;

        LVITEMW item = {};
        item.mask = LVIF_TEXT;
        item.iItem = i;
        std::wstring idStr = toWide(std::to_string(e->id));
        item.pszText = const_cast<wchar_t*>(idStr.c_str());
        ListView_InsertItem(hDeptList, &item);

        setListCell(hDeptList, i, 1, e->name);
        setListCell(hDeptList, i, 2, getDepartmentName(e->department));
        setListCell(hDeptList, i, 3, e->designation);
        setListCell(hDeptList, i, 4, formatCurrency(e->basicSalary));
        setListCell(hDeptList, i, 5, formatCurrency(e->grossSalary));
        setListCell(hDeptList, i, 6, formatCurrency(e->netSalary));
    }

    std::string summary = "Employees: " + std::to_string(matchCount) +
                          "   |   Total Basic: " + formatCurrency(deptBasic) +
                          "   |   Total Gross: " + formatCurrency(deptGross) +
                          "   |   Total Net: " + formatCurrency(deptNet);
    SetWindowTextW(hDeptSummary, toWide(summary).c_str());
}

static void refreshAttendanceList() {
    ListView_DeleteAllItems(hAttList);
    for (int i = 0; i < g_employeeCount; i++) {
        LVITEMW item = {};
        item.mask = LVIF_TEXT;
        item.iItem = i;
        std::wstring idStr = toWide(std::to_string(g_employees[i].id));
        item.pszText = const_cast<wchar_t*>(idStr.c_str());
        ListView_InsertItem(hAttList, &item);

        setListCell(hAttList, i, 1, g_employees[i].name);
        setListCell(hAttList, i, 2, getDepartmentName(g_employees[i].department));
        setListCell(hAttList, i, 3, g_employees[i].designation);
        setListCell(hAttList, i, 4, std::to_string(g_employees[i].presentDays));
        setListCell(hAttList, i, 5, std::to_string(g_employees[i].absentDays));
    }
}

static void populatePayrollForm(const Employee& emp) {
    setEditText(hPayId, std::to_string(emp.id));
    setEditText(hPayBasicRo, formatCurrency(emp.basicSalary));
    setEditText(hPayAllowPct, formatPlainDecimal(emp.allowancePercent));
    setEditText(hPayHouse, formatPlainDecimal(emp.houseAllowance));
    setEditText(hPayMedical, formatPlainDecimal(emp.medicalAllowance));
    setEditText(hPayBonus, formatPlainDecimal(emp.bonus));
    setEditText(hPayDeductPct, formatPlainDecimal(emp.deductionPercent));
    setEditText(hPayDeduct, formatPlainDecimal(emp.otherDeductions));
    setEditText(hPayPromDesig, emp.designation);

    std::string summary = "Allowances: " + formatCurrency(getTotalAllowances(emp)) +
                          "  |  Gross: " + formatCurrency(emp.grossSalary) +
                          "  |  Tax/Mo: " + formatCurrency(emp.monthlyTax) +
                          "  |  Net: " + formatCurrency(emp.netSalary);
    SetWindowTextW(hPaySummary, toWide(summary).c_str());
}

static void refreshPayrollList() {
    ListView_DeleteAllItems(hPayList);
    for (int i = 0; i < g_employeeCount; i++) {
        const Employee& e = g_employees[i];
        LVITEMW item = {};
        item.mask = LVIF_TEXT;
        item.iItem = i;
        std::wstring idStr = toWide(std::to_string(e.id));
        item.pszText = const_cast<wchar_t*>(idStr.c_str());
        ListView_InsertItem(hPayList, &item);

        setListCell(hPayList, i, 1, e.name);
        setListCell(hPayList, i, 2, formatCurrency(e.basicSalary));
        setListCell(hPayList, i, 3, formatCurrency(getTotalAllowances(e)));
        setListCell(hPayList, i, 4, formatCurrency(e.grossSalary));
        setListCell(hPayList, i, 5, formatCurrency(e.monthlyTax));
        setListCell(hPayList, i, 6, formatCurrency(getPercentDeductionAmount(e) + e.otherDeductions));
        setListCell(hPayList, i, 7, formatCurrency(e.netSalary));
    }
}

static void refreshIncrementHistoryList() {
    ListView_DeleteAllItems(hIncList);

    struct HistRow {
        int empId;
        std::string empName;
        std::string deptName;
        IncrementRecord rec;
    };
    std::vector<HistRow> rows;

    for (int i = 0; i < g_employeeCount; i++) {
        const Employee& e = g_employees[i];
        if (g_incHistoryFilterId > 0 && e.id != g_incHistoryFilterId) {
            continue;
        }
        // Reverse order per employee so latest changes appear first
        for (int j = static_cast<int>(e.incrementHistory.size()) - 1; j >= 0; j--) {
            HistRow r;
            r.empId = e.id;
            r.empName = e.name;
            r.deptName = getDepartmentName(e.department);
            r.rec = e.incrementHistory[static_cast<size_t>(j)];
            rows.push_back(r);
        }
    }

    for (size_t i = 0; i < rows.size(); i++) {
        const HistRow& r = rows[i];
        LVITEMW item = {};
        item.mask = LVIF_TEXT;
        item.iItem = static_cast<int>(i);
        std::wstring idStr = toWide(std::to_string(r.empId));
        item.pszText = const_cast<wchar_t*>(idStr.c_str());
        ListView_InsertItem(hIncList, &item);

        setListCell(hIncList, static_cast<int>(i), 1, r.empName);
        setListCell(hIncList, static_cast<int>(i), 2, r.deptName);
        setListCell(hIncList, static_cast<int>(i), 3, r.rec.dateLabel);
        setListCell(hIncList, static_cast<int>(i), 4,
                    (r.rec.type == INC_PERCENTAGE) ? "Percentage (%)" : "Fixed (Rs.)");

        std::string valText = (r.rec.type == INC_PERCENTAGE)
                                  ? ("+" + formatPlainDecimal(r.rec.value) + "%")
                                  : ("+" + formatCurrency(r.rec.value));
        setListCell(hIncList, static_cast<int>(i), 5, valText);
        setListCell(hIncList, static_cast<int>(i), 6, formatCurrency(r.rec.previousSalary));
        setListCell(hIncList, static_cast<int>(i), 7, formatCurrency(r.rec.newSalary));
    }

    if (g_incHistoryFilterId > 0) {
        Employee* emp = searchEmployee(g_employees, g_employeeCount, g_incHistoryFilterId, "");
        if (emp != nullptr) {
            std::string msg = "Showing history for ID " + std::to_string(emp->id) + " (" + emp->name +
                              ")  |  Current Basic: " + formatCurrency(emp->basicSalary) +
                              "  |  Records: " + std::to_string(rows.size());
            SetWindowTextW(hIncSummary, toWide(msg).c_str());
            return;
        }
    }

    std::string msg = "Showing all employees' increment history  |  Total History Entries: " +
                      std::to_string(rows.size());
    SetWindowTextW(hIncSummary, toWide(msg).c_str());
}

static void updateIncrementTargetUi() {
    int targetIdx = static_cast<int>(SendMessageW(hIncTarget, CB_GETCURSEL, 0, 0));
    bool isDept = (targetIdx == 1);
    EnableWindow(hIncEmpId, isDept ? FALSE : TRUE);
    EnableWindow(hIncDeptCombo, isDept ? TRUE : FALSE);
}

static void showPageGroup(HWND* arr, int count, int cmdShow) {
    for (int i = 0; i < count; i++) {
        ShowWindow(arr[i], cmdShow);
    }
}

static void switchPage(NavPage page) {
    g_currentPage = page;

    showPageGroup(g_empControls, g_empCtrlCount, (page == PAGE_EMPLOYEES) ? SW_SHOW : SW_HIDE);
    showPageGroup(g_deptControls, g_deptCtrlCount, (page == PAGE_DEPARTMENTS) ? SW_SHOW : SW_HIDE);
    showPageGroup(g_attControls, g_attCtrlCount, (page == PAGE_ATTENDANCE) ? SW_SHOW : SW_HIDE);
    showPageGroup(g_payControls, g_payCtrlCount, (page == PAGE_PAYROLL) ? SW_SHOW : SW_HIDE);
    showPageGroup(g_incControls, g_incCtrlCount, (page == PAGE_INCREMENTS) ? SW_SHOW : SW_HIDE);
    showPageGroup(g_repControls, g_repCtrlCount, (page == PAGE_REPORTS) ? SW_SHOW : SW_HIDE);

    if (page == PAGE_EMPLOYEES) {
        SetWindowTextW(g_pageTitle, L"1. Employee Management");
        refreshEmployeeList(getEditText(hEmpSearch));
    } else if (page == PAGE_DEPARTMENTS) {
        SetWindowTextW(g_pageTitle, L"2. Department Management");
        refreshDepartmentList();
    } else if (page == PAGE_ATTENDANCE) {
        SetWindowTextW(g_pageTitle, L"3. Attendance Management");
        refreshAttendanceList();
    } else if (page == PAGE_PAYROLL) {
        SetWindowTextW(g_pageTitle, L"4. Payroll Management (Pakistan Tax Year 2026-27)");
        refreshPayrollList();
    } else if (page == PAGE_INCREMENTS) {
        SetWindowTextW(g_pageTitle, L"5. Salary Increment System & History");
        updateIncrementTargetUi();
        refreshIncrementHistoryList();
    } else if (page == PAGE_REPORTS) {
        SetWindowTextW(g_pageTitle, L"6. Payslip Summary, Export & Monthly Reports");
    }
    updateStatusBar();
}

static void clearEmployeeForm() {
    g_selectedEmpId = -1;
    setEditText(hEmpId, std::to_string(getNextSuggestedId()));
    setEditText(hEmpName, "");
    setEditText(hEmpContact, "");
    SendMessageW(hEmpDept, CB_SETCURSEL, 0, 0);
    setEditText(hEmpDesig, "");
    setEditText(hEmpBasic, "");
    setEditText(hEmpAllowPct, "0");
    setEditText(hEmpHouseAllow, "0");
    setEditText(hEmpDeductPct, "0");
    setEditText(hEmpOtherDeduct, "0");
    if (hEmpList != nullptr) {
        int sel = ListView_GetNextItem(hEmpList, -1, LVNI_SELECTED);
        if (sel != -1) {
            ListView_SetItemState(hEmpList, sel, 0, LVIS_SELECTED);
        }
    }
}

static void createUI(HWND hwnd) {
    g_fontRegular = CreateFontW(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    g_fontBold = CreateFontW(16, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                             DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                             CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    g_fontTitle = CreateFontW(21, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                              DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                              CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    g_fontMono = CreateFontW(15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                             DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                             CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, L"Consolas");

    // Left Navigation Sidebar
    makeCtrl(hwnd, L"STATIC", L"PAYROLL SYSTEM", SS_LEFT, 16, 18, 178, 30, 0, g_fontTitle, nullptr, nullptr, 0);
    makeCtrl(hwnd, L"BUTTON", L"1. Employees", BS_PUSHBUTTON, 16, 62, 174, 36, ID_NAV_EMPLOYEES, g_fontBold, nullptr, nullptr, 0);
    makeCtrl(hwnd, L"BUTTON", L"2. Departments", BS_PUSHBUTTON, 16, 104, 174, 36, ID_NAV_DEPARTMENTS, g_fontBold, nullptr, nullptr, 0);
    makeCtrl(hwnd, L"BUTTON", L"3. Attendance", BS_PUSHBUTTON, 16, 146, 174, 36, ID_NAV_ATTENDANCE, g_fontBold, nullptr, nullptr, 0);
    makeCtrl(hwnd, L"BUTTON", L"4. Payroll", BS_PUSHBUTTON, 16, 188, 174, 36, ID_NAV_PAYROLL, g_fontBold, nullptr, nullptr, 0);
    makeCtrl(hwnd, L"BUTTON", L"5. Increments", BS_PUSHBUTTON, 16, 230, 174, 36, ID_NAV_INCREMENTS, g_fontBold, nullptr, nullptr, 0);
    makeCtrl(hwnd, L"BUTTON", L"6. Reports & Slip", BS_PUSHBUTTON, 16, 272, 174, 36, ID_NAV_REPORTS, g_fontBold, nullptr, nullptr, 0);

    makeCtrl(hwnd, L"BUTTON", L"Save Data (CSV)", BS_PUSHBUTTON, 16, 338, 174, 30, ID_SIDE_SAVE_BTN, g_fontRegular, nullptr, nullptr, 0);
    makeCtrl(hwnd, L"BUTTON", L"Reload Data", BS_PUSHBUTTON, 16, 374, 174, 30, ID_SIDE_RELOAD_BTN, g_fontRegular, nullptr, nullptr, 0);

    g_statusLabel = makeCtrl(hwnd, L"STATIC", L"", SS_LEFT, 16, 425, 178, 200, 0, g_fontRegular, nullptr, nullptr, 0);

    // Main Section Header
    g_pageTitle = makeCtrl(hwnd, L"STATIC", L"1. Employee Management", SS_LEFT, 210, 16, 950, 30, 0, g_fontTitle, nullptr, nullptr, 0);

    // ==================== PAGE 1: EMPLOYEES ====================
    makeCtrl(hwnd, L"BUTTON", L"Employee Details (Select a row below to Edit / Update)", BS_GROUPBOX,
             210, 52, 955, 184, 0, g_fontBold, g_empControls, &g_empCtrlCount, 48);

    makeCtrl(hwnd, L"STATIC", L"Employee ID:", SS_LEFT, 225, 82, 85, 22, 0, g_fontRegular, g_empControls, &g_empCtrlCount, 48);
    hEmpId = makeCtrl(hwnd, L"EDIT", L"", WS_BORDER | WS_TABSTOP | ES_AUTOHSCROLL | ES_NUMBER,
                      315, 79, 80, 24, ID_EMP_ID, g_fontRegular, g_empControls, &g_empCtrlCount, 48);

    makeCtrl(hwnd, L"STATIC", L"Full Name:", SS_LEFT, 412, 82, 72, 22, 0, g_fontRegular, g_empControls, &g_empCtrlCount, 48);
    hEmpName = makeCtrl(hwnd, L"EDIT", L"", WS_BORDER | WS_TABSTOP | ES_AUTOHSCROLL,
                        490, 79, 250, 24, ID_EMP_NAME, g_fontRegular, g_empControls, &g_empCtrlCount, 48);

    makeCtrl(hwnd, L"STATIC", L"Contact No:", SS_LEFT, 758, 82, 82, 22, 0, g_fontRegular, g_empControls, &g_empCtrlCount, 48);
    hEmpContact = makeCtrl(hwnd, L"EDIT", L"", WS_BORDER | WS_TABSTOP | ES_AUTOHSCROLL,
                           845, 79, 302, 24, ID_EMP_CONTACT, g_fontRegular, g_empControls, &g_empCtrlCount, 48);

    makeCtrl(hwnd, L"STATIC", L"Department:", SS_LEFT, 225, 117, 85, 22, 0, g_fontRegular, g_empControls, &g_empCtrlCount, 48);
    hEmpDept = makeCtrl(hwnd, L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_VSCROLL | WS_TABSTOP,
                        315, 114, 210, 180, ID_EMP_DEPT, g_fontRegular, g_empControls, &g_empCtrlCount, 48);
    for (int i = 0; i < DEPT_COUNT; i++) {
        SendMessageW(hEmpDept, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(toWide(DEPT_NAMES[i]).c_str()));
    }
    SendMessageW(hEmpDept, CB_SETCURSEL, 0, 0);

    makeCtrl(hwnd, L"STATIC", L"Designation:", SS_LEFT, 542, 117, 85, 22, 0, g_fontRegular, g_empControls, &g_empCtrlCount, 48);
    hEmpDesig = makeCtrl(hwnd, L"EDIT", L"", WS_BORDER | WS_TABSTOP | ES_AUTOHSCROLL,
                         632, 114, 215, 24, ID_EMP_DESIG, g_fontRegular, g_empControls, &g_empCtrlCount, 48);

    makeCtrl(hwnd, L"STATIC", L"Basic Salary:", SS_LEFT, 865, 117, 85, 22, 0, g_fontRegular, g_empControls, &g_empCtrlCount, 48);
    hEmpBasic = makeCtrl(hwnd, L"EDIT", L"", WS_BORDER | WS_TABSTOP | ES_AUTOHSCROLL,
                         955, 114, 192, 24, ID_EMP_BASIC, g_fontRegular, g_empControls, &g_empCtrlCount, 48);

    makeCtrl(hwnd, L"STATIC", L"Allowance (%):", SS_LEFT, 225, 152, 95, 22, 0, g_fontRegular, g_empControls, &g_empCtrlCount, 48);
    hEmpAllowPct = makeCtrl(hwnd, L"EDIT", L"0", WS_BORDER | WS_TABSTOP | ES_AUTOHSCROLL,
                            325, 149, 75, 24, ID_EMP_ALLOW_PCT, g_fontRegular, g_empControls, &g_empCtrlCount, 48);

    makeCtrl(hwnd, L"STATIC", L"House/Fixed Allow.:", SS_LEFT, 415, 152, 125, 22, 0, g_fontRegular, g_empControls, &g_empCtrlCount, 48);
    hEmpHouseAllow = makeCtrl(hwnd, L"EDIT", L"0", WS_BORDER | WS_TABSTOP | ES_AUTOHSCROLL,
                              545, 149, 105, 24, ID_EMP_HOUSE_ALLOW, g_fontRegular, g_empControls, &g_empCtrlCount, 48);

    makeCtrl(hwnd, L"STATIC", L"Deduction (%):", SS_LEFT, 668, 152, 95, 22, 0, g_fontRegular, g_empControls, &g_empCtrlCount, 48);
    hEmpDeductPct = makeCtrl(hwnd, L"EDIT", L"0", WS_BORDER | WS_TABSTOP | ES_AUTOHSCROLL,
                             768, 149, 75, 24, ID_EMP_DEDUCT_PCT, g_fontRegular, g_empControls, &g_empCtrlCount, 48);

    makeCtrl(hwnd, L"STATIC", L"Other Deduct. (Rs.):", SS_LEFT, 860, 152, 125, 22, 0, g_fontRegular, g_empControls, &g_empCtrlCount, 48);
    hEmpOtherDeduct = makeCtrl(hwnd, L"EDIT", L"0", WS_BORDER | WS_TABSTOP | ES_AUTOHSCROLL,
                               990, 149, 157, 24, ID_EMP_OTHER_DEDUCT, g_fontRegular, g_empControls, &g_empCtrlCount, 48);

    makeCtrl(hwnd, L"BUTTON", L"Add Employee", BS_PUSHBUTTON, 225, 190, 130, 32, ID_EMP_ADD_BTN, g_fontBold, g_empControls, &g_empCtrlCount, 48);
    makeCtrl(hwnd, L"BUTTON", L"Update Employee", BS_PUSHBUTTON, 365, 190, 145, 32, ID_EMP_UPDATE_BTN, g_fontBold, g_empControls, &g_empCtrlCount, 48);
    makeCtrl(hwnd, L"BUTTON", L"Delete Employee", BS_PUSHBUTTON, 520, 190, 135, 32, ID_EMP_DEL_BTN, g_fontRegular, g_empControls, &g_empCtrlCount, 48);
    makeCtrl(hwnd, L"BUTTON", L"Clear Form", BS_PUSHBUTTON, 665, 190, 105, 32, ID_EMP_CLEAR_BTN, g_fontRegular, g_empControls, &g_empCtrlCount, 48);
    makeCtrl(hwnd, L"BUTTON", L"Generate Payslip", BS_PUSHBUTTON, 815, 190, 155, 32, ID_EMP_SLIP_BTN, g_fontRegular, g_empControls, &g_empCtrlCount, 48);
    makeCtrl(hwnd, L"BUTTON", L"Increment History", BS_PUSHBUTTON, 980, 190, 165, 32, ID_EMP_HIST_BTN, g_fontRegular, g_empControls, &g_empCtrlCount, 48);

    makeCtrl(hwnd, L"STATIC", L"Search (ID or Name):", SS_LEFT, 210, 248, 135, 22, 0, g_fontRegular, g_empControls, &g_empCtrlCount, 48);
    hEmpSearch = makeCtrl(hwnd, L"EDIT", L"", WS_BORDER | WS_TABSTOP | ES_AUTOHSCROLL,
                          350, 245, 240, 24, ID_EMP_SEARCH_BOX, g_fontRegular, g_empControls, &g_empCtrlCount, 48);
    makeCtrl(hwnd, L"BUTTON", L"Search", BS_PUSHBUTTON, 600, 244, 90, 26, ID_EMP_SEARCH_BTN, g_fontRegular, g_empControls, &g_empCtrlCount, 48);
    makeCtrl(hwnd, L"BUTTON", L"Show All", BS_PUSHBUTTON, 700, 244, 90, 26, ID_EMP_SHOWALL_BTN, g_fontRegular, g_empControls, &g_empCtrlCount, 48);

    hEmpList = makeCtrl(hwnd, WC_LISTVIEWW, L"", WS_BORDER | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
                        210, 280, 955, 370, ID_EMP_LIST, g_fontRegular, g_empControls, &g_empCtrlCount, 48);
    ListView_SetExtendedListViewStyle(hEmpList, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
    addColumn(hEmpList, 0, L"ID", 44);
    addColumn(hEmpList, 1, L"Name", 130);
    addColumn(hEmpList, 2, L"Contact", 98);
    addColumn(hEmpList, 3, L"Department", 125);
    addColumn(hEmpList, 4, L"Designation", 110);
    addColumn(hEmpList, 5, L"Basic Salary", 92);
    addColumn(hEmpList, 6, L"Allowances", 88);
    addColumn(hEmpList, 7, L"Deductions", 88);
    addColumn(hEmpList, 8, L"Gross Salary", 90);
    addColumn(hEmpList, 9, L"Net Salary", 90);

    // ==================== PAGE 2: DEPARTMENTS ====================
    makeCtrl(hwnd, L"STATIC", L"Select Department:", SS_LEFT, 210, 62, 130, 22, 0, g_fontRegular, g_deptControls, &g_deptCtrlCount, 24);
    hDeptCombo = makeCtrl(hwnd, L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_VSCROLL,
                          345, 59, 240, 180, ID_DEPT_COMBO, g_fontRegular, g_deptControls, &g_deptCtrlCount, 24);
    SendMessageW(hDeptCombo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"All Departments"));
    for (int i = 0; i < DEPT_COUNT; i++) {
        SendMessageW(hDeptCombo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(toWide(DEPT_NAMES[i]).c_str()));
    }
    SendMessageW(hDeptCombo, CB_SETCURSEL, 0, 0);
    makeCtrl(hwnd, L"BUTTON", L"View Department", BS_PUSHBUTTON, 600, 58, 145, 26, ID_DEPT_FILTER_BTN, g_fontBold, g_deptControls, &g_deptCtrlCount, 24);
    hDeptSummary = makeCtrl(hwnd, L"STATIC", L"", SS_LEFT, 210, 96, 955, 24, ID_DEPT_SUMMARY_LBL, g_fontBold, g_deptControls, &g_deptCtrlCount, 24);

    hDeptList = makeCtrl(hwnd, WC_LISTVIEWW, L"", WS_BORDER | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
                         210, 128, 955, 522, ID_DEPT_LIST, g_fontRegular, g_deptControls, &g_deptCtrlCount, 24);
    ListView_SetExtendedListViewStyle(hDeptList, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
    addColumn(hDeptList, 0, L"ID", 55);
    addColumn(hDeptList, 1, L"Name", 185);
    addColumn(hDeptList, 2, L"Department", 180);
    addColumn(hDeptList, 3, L"Designation", 160);
    addColumn(hDeptList, 4, L"Basic Salary", 125);
    addColumn(hDeptList, 5, L"Gross Salary", 125);
    addColumn(hDeptList, 6, L"Net Salary", 125);

    // ==================== PAGE 3: ATTENDANCE ====================
    makeCtrl(hwnd, L"BUTTON", L"Enter Monthly Attendance", BS_GROUPBOX,
             210, 52, 955, 120, 0, g_fontBold, g_attControls, &g_attCtrlCount, 24);

    makeCtrl(hwnd, L"STATIC", L"Employee ID:", SS_LEFT, 225, 85, 90, 22, 0, g_fontRegular, g_attControls, &g_attCtrlCount, 24);
    hAttId = makeCtrl(hwnd, L"EDIT", L"", WS_BORDER | ES_AUTOHSCROLL | ES_NUMBER,
                      320, 82, 85, 24, ID_ATT_ID, g_fontRegular, g_attControls, &g_attCtrlCount, 24);

    makeCtrl(hwnd, L"STATIC", L"Present Days:", SS_LEFT, 425, 85, 92, 22, 0, g_fontRegular, g_attControls, &g_attCtrlCount, 24);
    hAttPresent = makeCtrl(hwnd, L"EDIT", L"0", WS_BORDER | ES_AUTOHSCROLL | ES_NUMBER,
                           522, 82, 80, 24, ID_ATT_PRESENT, g_fontRegular, g_attControls, &g_attCtrlCount, 24);

    makeCtrl(hwnd, L"STATIC", L"Absent Days:", SS_LEFT, 622, 85, 88, 22, 0, g_fontRegular, g_attControls, &g_attCtrlCount, 24);
    hAttAbsent = makeCtrl(hwnd, L"EDIT", L"0", WS_BORDER | ES_AUTOHSCROLL | ES_NUMBER,
                          715, 82, 80, 24, ID_ATT_ABSENT, g_fontRegular, g_attControls, &g_attCtrlCount, 24);

    makeCtrl(hwnd, L"BUTTON", L"Save Attendance", BS_PUSHBUTTON, 820, 80, 165, 28, ID_ATT_SAVE_BTN, g_fontBold, g_attControls, &g_attCtrlCount, 24);
    makeCtrl(hwnd, L"STATIC", L"Tip: Click any employee row below to select them, then update Present and Absent days (total <= 31).",
             SS_LEFT, 225, 128, 860, 22, 0, g_fontRegular, g_attControls, &g_attCtrlCount, 24);

    hAttList = makeCtrl(hwnd, WC_LISTVIEWW, L"", WS_BORDER | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
                        210, 185, 955, 465, ID_ATT_LIST, g_fontRegular, g_attControls, &g_attCtrlCount, 24);
    ListView_SetExtendedListViewStyle(hAttList, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
    addColumn(hAttList, 0, L"ID", 65);
    addColumn(hAttList, 1, L"Name", 225);
    addColumn(hAttList, 2, L"Department", 215);
    addColumn(hAttList, 3, L"Designation", 190);
    addColumn(hAttList, 4, L"Present Days", 125);
    addColumn(hAttList, 5, L"Absent Days", 125);

    // ==================== PAGE 4: PAYROLL ====================
    makeCtrl(hwnd, L"BUTTON", L"Salary Allowances, Deductions & Tax Calculation", BS_GROUPBOX,
             210, 52, 955, 152, 0, g_fontBold, g_payControls, &g_payCtrlCount, 48);

    makeCtrl(hwnd, L"STATIC", L"Employee ID:", SS_LEFT, 225, 80, 85, 22, 0, g_fontRegular, g_payControls, &g_payCtrlCount, 48);
    hPayId = makeCtrl(hwnd, L"EDIT", L"", WS_BORDER | ES_AUTOHSCROLL | ES_NUMBER,
                      315, 77, 70, 24, ID_PAY_ID, g_fontRegular, g_payControls, &g_payCtrlCount, 48);

    makeCtrl(hwnd, L"STATIC", L"Basic Salary:", SS_LEFT, 400, 80, 82, 22, 0, g_fontRegular, g_payControls, &g_payCtrlCount, 48);
    hPayBasicRo = makeCtrl(hwnd, L"EDIT", L"Rs. 0.00", WS_BORDER | ES_READONLY,
                           488, 77, 130, 24, ID_PAY_BASIC_RO, g_fontRegular, g_payControls, &g_payCtrlCount, 48);

    makeCtrl(hwnd, L"STATIC", L"Allowance (%):", SS_LEFT, 634, 80, 95, 22, 0, g_fontRegular, g_payControls, &g_payCtrlCount, 48);
    hPayAllowPct = makeCtrl(hwnd, L"EDIT", L"0", WS_BORDER | ES_AUTOHSCROLL,
                            734, 77, 75, 24, ID_PAY_ALLOW_PCT, g_fontRegular, g_payControls, &g_payCtrlCount, 48);

    makeCtrl(hwnd, L"STATIC", L"House Allow.:", SS_LEFT, 826, 80, 90, 22, 0, g_fontRegular, g_payControls, &g_payCtrlCount, 48);
    hPayHouse = makeCtrl(hwnd, L"EDIT", L"0", WS_BORDER | ES_AUTOHSCROLL,
                         920, 77, 110, 24, ID_PAY_HOUSE, g_fontRegular, g_payControls, &g_payCtrlCount, 48);

    makeCtrl(hwnd, L"STATIC", L"Medical Allow.:", SS_LEFT, 225, 115, 95, 22, 0, g_fontRegular, g_payControls, &g_payCtrlCount, 48);
    hPayMedical = makeCtrl(hwnd, L"EDIT", L"0", WS_BORDER | ES_AUTOHSCROLL,
                           325, 112, 100, 24, ID_PAY_MEDICAL, g_fontRegular, g_payControls, &g_payCtrlCount, 48);

    makeCtrl(hwnd, L"STATIC", L"Bonus (Rs.):", SS_LEFT, 442, 115, 76, 22, 0, g_fontRegular, g_payControls, &g_payCtrlCount, 48);
    hPayBonus = makeCtrl(hwnd, L"EDIT", L"0", WS_BORDER | ES_AUTOHSCROLL,
                         522, 112, 96, 24, ID_PAY_BONUS, g_fontRegular, g_payControls, &g_payCtrlCount, 48);

    makeCtrl(hwnd, L"STATIC", L"Deduction (%):", SS_LEFT, 634, 115, 95, 22, 0, g_fontRegular, g_payControls, &g_payCtrlCount, 48);
    hPayDeductPct = makeCtrl(hwnd, L"EDIT", L"0", WS_BORDER | ES_AUTOHSCROLL,
                             734, 112, 75, 24, ID_PAY_DEDUCT_PCT, g_fontRegular, g_payControls, &g_payCtrlCount, 48);

    makeCtrl(hwnd, L"STATIC", L"Other Deduct.:", SS_LEFT, 826, 115, 90, 22, 0, g_fontRegular, g_payControls, &g_payCtrlCount, 48);
    hPayDeduct = makeCtrl(hwnd, L"EDIT", L"0", WS_BORDER | ES_AUTOHSCROLL,
                          920, 112, 110, 24, ID_PAY_DEDUCT, g_fontRegular, g_payControls, &g_payCtrlCount, 48);

    makeCtrl(hwnd, L"BUTTON", L"Calculate Net Salary", BS_PUSHBUTTON, 225, 154, 160, 30, ID_PAY_CALC_BTN, g_fontBold, g_payControls, &g_payCtrlCount, 48);
    makeCtrl(hwnd, L"BUTTON", L"Generate Payslip", BS_PUSHBUTTON, 395, 154, 135, 30, ID_PAY_SLIP_BTN, g_fontRegular, g_payControls, &g_payCtrlCount, 48);
    hPaySummary = makeCtrl(hwnd, L"STATIC", L"Select an employee below to edit allowances, deductions, or calculate salary.",
                           SS_LEFT, 542, 159, 610, 22, ID_PAY_SUMMARY_LBL, g_fontBold, g_payControls, &g_payCtrlCount, 48);

    makeCtrl(hwnd, L"BUTTON", L"Quick Salary Increment & Promotion", BS_GROUPBOX,
             210, 214, 955, 112, 0, g_fontBold, g_payControls, &g_payCtrlCount, 48);

    makeCtrl(hwnd, L"STATIC", L"Increment Mode:", SS_LEFT, 225, 243, 108, 22, 0, g_fontRegular, g_payControls, &g_payCtrlCount, 48);
    hPayIncType = makeCtrl(hwnd, L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_VSCROLL,
                           338, 240, 145, 120, ID_PAY_INC_TYPE, g_fontRegular, g_payControls, &g_payCtrlCount, 48);
    SendMessageW(hPayIncType, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Percentage (%)"));
    SendMessageW(hPayIncType, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Fixed Amount (Rs.)"));
    SendMessageW(hPayIncType, CB_SETCURSEL, 0, 0);

    makeCtrl(hwnd, L"STATIC", L"Value:", SS_LEFT, 498, 243, 45, 22, 0, g_fontRegular, g_payControls, &g_payCtrlCount, 48);
    hPayIncVal = makeCtrl(hwnd, L"EDIT", L"10", WS_BORDER | ES_AUTOHSCROLL,
                          548, 240, 100, 24, ID_PAY_INC_VAL, g_fontRegular, g_payControls, &g_payCtrlCount, 48);
    makeCtrl(hwnd, L"BUTTON", L"Apply Increment", BS_PUSHBUTTON, 662, 238, 140, 28, ID_PAY_INC_BTN, g_fontBold, g_payControls, &g_payCtrlCount, 48);
    makeCtrl(hwnd, L"BUTTON", L"View Increment History / Bulk", BS_PUSHBUTTON, 814, 238, 215, 28, ID_PAY_HIST_BTN, g_fontRegular, g_payControls, &g_payCtrlCount, 48);

    makeCtrl(hwnd, L"STATIC", L"New Designation:", SS_LEFT, 225, 282, 112, 22, 0, g_fontRegular, g_payControls, &g_payCtrlCount, 48);
    hPayPromDesig = makeCtrl(hwnd, L"EDIT", L"", WS_BORDER | ES_AUTOHSCROLL,
                             342, 279, 200, 24, ID_PAY_PROM_DESIG, g_fontRegular, g_payControls, &g_payCtrlCount, 48);
    makeCtrl(hwnd, L"STATIC", L"Promotion Raise (Rs.):", SS_LEFT, 558, 282, 138, 22, 0, g_fontRegular, g_payControls, &g_payCtrlCount, 48);
    hPayPromRaise = makeCtrl(hwnd, L"EDIT", L"0", WS_BORDER | ES_AUTOHSCROLL,
                             700, 279, 115, 24, ID_PAY_PROM_RAISE, g_fontRegular, g_payControls, &g_payCtrlCount, 48);
    makeCtrl(hwnd, L"BUTTON", L"Promote Employee", BS_PUSHBUTTON, 828, 277, 155, 28, ID_PAY_PROM_BTN, g_fontRegular, g_payControls, &g_payCtrlCount, 48);

    hPayList = makeCtrl(hwnd, WC_LISTVIEWW, L"", WS_BORDER | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
                        210, 338, 955, 312, ID_PAY_LIST, g_fontRegular, g_payControls, &g_payCtrlCount, 48);
    ListView_SetExtendedListViewStyle(hPayList, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
    addColumn(hPayList, 0, L"ID", 50);
    addColumn(hPayList, 1, L"Name", 150);
    addColumn(hPayList, 2, L"Basic Salary", 125);
    addColumn(hPayList, 3, L"Allowances+Bonus", 130);
    addColumn(hPayList, 4, L"Gross Salary", 125);
    addColumn(hPayList, 5, L"Monthly Tax", 115);
    addColumn(hPayList, 6, L"Ded% + Other", 120);
    addColumn(hPayList, 7, L"Net Salary", 130);

    // ==================== PAGE 5: INCREMENTS & HISTORY ====================
    makeCtrl(hwnd, L"BUTTON", L"Apply Salary Increment (Individual or Department Bulk)", BS_GROUPBOX,
             210, 52, 955, 136, 0, g_fontBold, g_incControls, &g_incCtrlCount, 32);

    makeCtrl(hwnd, L"STATIC", L"Target:", SS_LEFT, 225, 84, 55, 22, 0, g_fontRegular, g_incControls, &g_incCtrlCount, 32);
    hIncTarget = makeCtrl(hwnd, L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_VSCROLL,
                          285, 81, 165, 120, ID_INC_TARGET, g_fontRegular, g_incControls, &g_incCtrlCount, 32);
    SendMessageW(hIncTarget, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Selected Employee"));
    SendMessageW(hIncTarget, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Entire Department"));
    SendMessageW(hIncTarget, CB_SETCURSEL, 0, 0);

    makeCtrl(hwnd, L"STATIC", L"Employee ID:", SS_LEFT, 468, 84, 85, 22, 0, g_fontRegular, g_incControls, &g_incCtrlCount, 32);
    hIncEmpId = makeCtrl(hwnd, L"EDIT", L"", WS_BORDER | ES_AUTOHSCROLL | ES_NUMBER,
                         558, 81, 80, 24, ID_INC_EMP_ID, g_fontRegular, g_incControls, &g_incCtrlCount, 32);

    makeCtrl(hwnd, L"STATIC", L"Department:", SS_LEFT, 655, 84, 82, 22, 0, g_fontRegular, g_incControls, &g_incCtrlCount, 32);
    hIncDeptCombo = makeCtrl(hwnd, L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_VSCROLL,
                             742, 81, 225, 180, ID_INC_DEPT_COMBO, g_fontRegular, g_incControls, &g_incCtrlCount, 32);
    SendMessageW(hIncDeptCombo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"All Departments"));
    for (int i = 0; i < DEPT_COUNT; i++) {
        SendMessageW(hIncDeptCombo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(toWide(DEPT_NAMES[i]).c_str()));
    }
    SendMessageW(hIncDeptCombo, CB_SETCURSEL, 0, 0);

    makeCtrl(hwnd, L"STATIC", L"Increment Type:", SS_LEFT, 225, 122, 102, 22, 0, g_fontRegular, g_incControls, &g_incCtrlCount, 32);
    hIncTypeCombo = makeCtrl(hwnd, L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_VSCROLL,
                             332, 119, 150, 120, ID_INC_TYPE_COMBO, g_fontRegular, g_incControls, &g_incCtrlCount, 32);
    SendMessageW(hIncTypeCombo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Percentage (%)"));
    SendMessageW(hIncTypeCombo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Fixed Amount (Rs.)"));
    SendMessageW(hIncTypeCombo, CB_SETCURSEL, 0, 0);

    makeCtrl(hwnd, L"STATIC", L"Value:", SS_LEFT, 498, 122, 45, 22, 0, g_fontRegular, g_incControls, &g_incCtrlCount, 32);
    hIncValue = makeCtrl(hwnd, L"EDIT", L"10", WS_BORDER | ES_AUTOHSCROLL,
                         548, 119, 95, 24, ID_INC_VALUE, g_fontRegular, g_incControls, &g_incCtrlCount, 32);

    makeCtrl(hwnd, L"STATIC", L"Date / Label:", SS_LEFT, 658, 122, 85, 22, 0, g_fontRegular, g_incControls, &g_incCtrlCount, 32);
    std::string defaultLabel = getCurrentDateLabel() + " - Annual Increment";
    hIncLabel = makeCtrl(hwnd, L"EDIT", toWide(defaultLabel).c_str(), WS_BORDER | ES_AUTOHSCROLL,
                         748, 119, 220, 24, ID_INC_LABEL, g_fontRegular, g_incControls, &g_incCtrlCount, 32);

    makeCtrl(hwnd, L"BUTTON", L"Apply Increment", BS_PUSHBUTTON, 982, 116, 165, 30, ID_INC_APPLY_BTN, g_fontBold, g_incControls, &g_incCtrlCount, 32);

    makeCtrl(hwnd, L"BUTTON", L"Filter by Emp ID", BS_PUSHBUTTON, 210, 198, 130, 26, ID_INC_FILTER_BTN, g_fontRegular, g_incControls, &g_incCtrlCount, 32);
    makeCtrl(hwnd, L"BUTTON", L"Show All History", BS_PUSHBUTTON, 350, 198, 130, 26, ID_INC_SHOWALL_BTN, g_fontRegular, g_incControls, &g_incCtrlCount, 32);
    hIncSummary = makeCtrl(hwnd, L"STATIC", L"", SS_LEFT, 495, 201, 670, 22, ID_INC_SUMMARY_LBL, g_fontBold, g_incControls, &g_incCtrlCount, 32);

    hIncList = makeCtrl(hwnd, WC_LISTVIEWW, L"", WS_BORDER | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
                        210, 234, 955, 416, ID_INC_LIST, g_fontRegular, g_incControls, &g_incCtrlCount, 32);
    ListView_SetExtendedListViewStyle(hIncList, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
    addColumn(hIncList, 0, L"Emp ID", 58);
    addColumn(hIncList, 1, L"Employee Name", 145);
    addColumn(hIncList, 2, L"Department", 140);
    addColumn(hIncList, 3, L"Date / Label", 195);
    addColumn(hIncList, 4, L"Type", 98);
    addColumn(hIncList, 5, L"Increment", 102);
    addColumn(hIncList, 6, L"Previous Salary", 108);
    addColumn(hIncList, 7, L"New Salary", 108);

    // ==================== PAGE 6: REPORTS & SLIP ====================
    makeCtrl(hwnd, L"STATIC", L"Employee ID:", SS_LEFT, 210, 62, 85, 22, 0, g_fontRegular, g_repControls, &g_repCtrlCount, 24);
    hRepId = makeCtrl(hwnd, L"EDIT", L"", WS_BORDER | ES_AUTOHSCROLL | ES_NUMBER,
                      300, 59, 85, 24, ID_REP_ID, g_fontRegular, g_repControls, &g_repCtrlCount, 24);
    makeCtrl(hwnd, L"BUTTON", L"Generate Payslip", BS_PUSHBUTTON, 400, 57, 155, 28, ID_REP_SLIP_BTN, g_fontBold, g_repControls, &g_repCtrlCount, 24);
    makeCtrl(hwnd, L"BUTTON", L"Export Payslip (.txt)", BS_PUSHBUTTON, 565, 57, 165, 28, ID_REP_EXPORT_BTN, g_fontBold, g_repControls, &g_repCtrlCount, 24);
    makeCtrl(hwnd, L"BUTTON", L"Monthly Payroll & Expenses", BS_PUSHBUTTON, 740, 57, 215, 28, ID_REP_MONTHLY_BTN, g_fontRegular, g_repControls, &g_repCtrlCount, 24);

    hRepOutput = makeCtrl(hwnd, L"EDIT", L"",
                          WS_BORDER | WS_VSCROLL | WS_HSCROLL | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL,
                          210, 100, 955, 550, ID_REP_OUTPUT, g_fontMono, g_repControls, &g_repCtrlCount, 24);
}

static bool readEmployeeFormFields(HWND hwnd, Employee& outEmp) {
    int id = 0;
    if (!parsePositiveInt(getEditText(hEmpId), id)) {
        MessageBoxW(hwnd, L"Please enter a valid positive numeric Employee ID.", L"Validation Error", MB_OK | MB_ICONWARNING);
        return false;
    }

    std::string name = getEditText(hEmpName);
    std::string contact = getEditText(hEmpContact);
    std::string desig = getEditText(hEmpDesig);
    if (name.empty() || contact.empty() || desig.empty()) {
        MessageBoxW(hwnd, L"Full Name, Contact Number, and Designation are required.", L"Validation Error", MB_OK | MB_ICONWARNING);
        return false;
    }
    if (!isValidContact(contact)) {
        MessageBoxW(hwnd, L"Please enter a valid Contact Number (7-20 characters, at least 7 digits; digits, spaces, '+', '-', '()' allowed).",
                    L"Validation Error", MB_OK | MB_ICONWARNING);
        return false;
    }

    double basic = 0.0;
    if (!parseDoubleValue(getEditText(hEmpBasic), basic, false)) {
        MessageBoxW(hwnd, L"Please enter a valid numeric Basic Salary greater than 0.", L"Validation Error", MB_OK | MB_ICONWARNING);
        return false;
    }

    double allowPct = 0.0, houseAllow = 0.0, deductPct = 0.0, otherDed = 0.0;
    if (!parseDoubleValue(getEditText(hEmpAllowPct), allowPct, true) || allowPct > 500.0) {
        MessageBoxW(hwnd, L"Allowance (%) must be a valid number between 0 and 500.", L"Validation Error", MB_OK | MB_ICONWARNING);
        return false;
    }
    if (!parseDoubleValue(getEditText(hEmpHouseAllow), houseAllow, true)) {
        MessageBoxW(hwnd, L"House / Fixed Allowance must be a valid number >= 0.", L"Validation Error", MB_OK | MB_ICONWARNING);
        return false;
    }
    if (!parseDoubleValue(getEditText(hEmpDeductPct), deductPct, true) || deductPct > 100.0) {
        MessageBoxW(hwnd, L"Deduction (%) must be a valid number between 0 and 100.", L"Validation Error", MB_OK | MB_ICONWARNING);
        return false;
    }
    if (!parseDoubleValue(getEditText(hEmpOtherDeduct), otherDed, true)) {
        MessageBoxW(hwnd, L"Other Deductions must be a valid number >= 0.", L"Validation Error", MB_OK | MB_ICONWARNING);
        return false;
    }

    int deptIdx = static_cast<int>(SendMessageW(hEmpDept, CB_GETCURSEL, 0, 0));
    if (deptIdx < 0 || deptIdx >= DEPT_COUNT) deptIdx = 0;

    outEmp.id = id;
    outEmp.name = name;
    outEmp.contact = contact;
    outEmp.department = static_cast<Department>(deptIdx);
    outEmp.designation = desig;
    outEmp.basicSalary = basic;
    outEmp.allowancePercent = allowPct;
    outEmp.houseAllowance = houseAllow;
    outEmp.deductionPercent = deductPct;
    outEmp.otherDeductions = otherDed;
    return true;
}

static void handleAddEmployee(HWND hwnd) {
    Employee newEmp;
    if (!readEmployeeFormFields(hwnd, newEmp)) {
        return;
    }

    if (!addEmployee(g_employees, g_employeeCount, newEmp)) {
        MessageBoxW(hwnd, L"Could not add employee. Employee ID already exists or capacity limit reached.",
                    L"Add Failed", MB_OK | MB_ICONERROR);
        return;
    }

    saveData(g_employees, g_employeeCount);
    clearEmployeeForm();
    refreshEmployeeList("");
    updateStatusBar();
    MessageBoxW(hwnd, L"Employee added and saved to CSV successfully.", L"Success", MB_OK | MB_ICONINFORMATION);
}

static void handleUpdateEmployee(HWND hwnd) {
    int originalId = g_selectedEmpId;
    if (originalId <= 0) {
        int typedId = 0;
        if (parsePositiveInt(getEditText(hEmpId), typedId) &&
            searchEmployee(g_employees, g_employeeCount, typedId, "") != nullptr) {
            originalId = typedId;
        }
    }

    if (originalId <= 0) {
        MessageBoxW(hwnd, L"Please select an employee row from the table (or enter an existing Employee ID) to update.",
                    L"No Employee Selected", MB_OK | MB_ICONWARNING);
        return;
    }

    Employee updatedEmp;
    if (!readEmployeeFormFields(hwnd, updatedEmp)) {
        return;
    }

    if (!updateEmployee(g_employees, g_employeeCount, originalId, updatedEmp)) {
        MessageBoxW(hwnd, L"Could not update employee. Make sure the Employee ID does not conflict with another employee.",
                    L"Update Failed", MB_OK | MB_ICONERROR);
        return;
    }

    g_selectedEmpId = updatedEmp.id;
    saveData(g_employees, g_employeeCount);
    refreshEmployeeList(getEditText(hEmpSearch));
    updateStatusBar();
    MessageBoxW(hwnd, L"Employee record updated and recalculated successfully.", L"Updated", MB_OK | MB_ICONINFORMATION);
}

static void handleDeleteEmployee(HWND hwnd) {
    int id = g_selectedEmpId;
    if (id <= 0 && !parsePositiveInt(getEditText(hEmpId), id)) {
        id = getSelectedRowId(hEmpList);
    }
    if (id <= 0) {
        MessageBoxW(hwnd, L"Select an employee from the list or enter a valid Employee ID to delete.",
                    L"Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }

    if (MessageBoxW(hwnd, L"Are you sure you want to delete this employee and their history?",
                    L"Confirm Delete", MB_YESNO | MB_ICONQUESTION) != IDYES) {
        return;
    }

    if (!deleteEmployee(g_employees, g_employeeCount, id)) {
        MessageBoxW(hwnd, L"Employee ID not found.", L"Not Found", MB_OK | MB_ICONERROR);
        return;
    }

    saveData(g_employees, g_employeeCount);
    clearEmployeeForm();
    refreshEmployeeList(getEditText(hEmpSearch));
    updateStatusBar();
    MessageBoxW(hwnd, L"Employee deleted successfully.", L"Deleted", MB_OK | MB_ICONINFORMATION);
}

static void handleSaveAttendance(HWND hwnd) {
    int id = 0;
    if (!parsePositiveInt(getEditText(hAttId), id)) {
        MessageBoxW(hwnd, L"Please enter or select a valid Employee ID.", L"Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }
    Employee* emp = searchEmployee(g_employees, g_employeeCount, id, "");
    if (emp == nullptr) {
        MessageBoxW(hwnd, L"Employee ID not found.", L"Not Found", MB_OK | MB_ICONERROR);
        return;
    }

    int present = 0;
    int absent = 0;
    if (!parseNonNegativeInt(getEditText(hAttPresent), present) ||
        !parseNonNegativeInt(getEditText(hAttAbsent), absent)) {
        MessageBoxW(hwnd, L"Please enter valid non-negative integers for Present and Absent days.",
                    L"Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }

    if (!manageAttendance(emp, present, absent)) {
        MessageBoxW(hwnd, L"Invalid attendance days. Present + Absent cannot exceed 31 days.",
                    L"Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }

    saveData(g_employees, g_employeeCount);
    refreshAttendanceList();
    MessageBoxW(hwnd, L"Attendance updated and saved.", L"Success", MB_OK | MB_ICONINFORMATION);
}

static void handleCalculatePayroll(HWND hwnd) {
    int id = 0;
    if (!parsePositiveInt(getEditText(hPayId), id)) {
        MessageBoxW(hwnd, L"Please select or enter a valid Employee ID.", L"Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }
    Employee* emp = searchEmployee(g_employees, g_employeeCount, id, "");
    if (emp == nullptr) {
        MessageBoxW(hwnd, L"Employee ID not found.", L"Not Found", MB_OK | MB_ICONERROR);
        return;
    }

    double allowPct = 0.0, house = 0.0, medical = 0.0, bonus = 0.0, deductPct = 0.0, deduct = 0.0;
    if (!parseDoubleValue(getEditText(hPayAllowPct), allowPct, true) || allowPct > 500.0) {
        MessageBoxW(hwnd, L"Allowance (%) must be a valid number between 0 and 500.", L"Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }
    if (!parseDoubleValue(getEditText(hPayDeductPct), deductPct, true) || deductPct > 100.0) {
        MessageBoxW(hwnd, L"Deduction (%) must be a valid number between 0 and 100.", L"Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }
    if (!parseDoubleValue(getEditText(hPayHouse), house, true) ||
        !parseDoubleValue(getEditText(hPayMedical), medical, true) ||
        !parseDoubleValue(getEditText(hPayBonus), bonus, true) ||
        !parseDoubleValue(getEditText(hPayDeduct), deduct, true)) {
        MessageBoxW(hwnd, L"Allowances, Bonus, and Other Deductions must be valid numbers (>= 0).",
                    L"Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }

    calculateSalaryFull(*emp, allowPct, house, medical, bonus, deductPct, deduct);
    saveData(g_employees, g_employeeCount);
    refreshPayrollList();
    populatePayrollForm(*emp);
    MessageBoxW(hwnd, L"Salary, allowances, deductions, and tax calculated successfully.", L"Success", MB_OK | MB_ICONINFORMATION);
}

static bool validateIncrementValue(HWND hwnd, IncrementType type, const std::string& valStr, double& outVal) {
    if (!parseDoubleValue(valStr, outVal, false)) {
        MessageBoxW(hwnd, L"Please enter a valid positive numeric Increment value (> 0).",
                    L"Validation Error", MB_OK | MB_ICONWARNING);
        return false;
    }
    if (type == INC_PERCENTAGE && outVal > 100.0) {
        MessageBoxW(hwnd, L"Percentage increment must be between 0.01 and 100.00%.",
                    L"Validation Error", MB_OK | MB_ICONWARNING);
        return false;
    }
    return true;
}

static void handleQuickPayrollIncrement(HWND hwnd) {
    int id = 0;
    if (!parsePositiveInt(getEditText(hPayId), id)) {
        MessageBoxW(hwnd, L"Please select or enter a valid Employee ID.", L"Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }
    Employee* emp = searchEmployee(g_employees, g_employeeCount, id, "");
    if (emp == nullptr) {
        MessageBoxW(hwnd, L"Employee ID not found.", L"Not Found", MB_OK | MB_ICONERROR);
        return;
    }

    int typeIdx = static_cast<int>(SendMessageW(hPayIncType, CB_GETCURSEL, 0, 0));
    IncrementType incType = (typeIdx == 1) ? INC_FIXED_AMOUNT : INC_PERCENTAGE;

    double val = 0.0;
    if (!validateIncrementValue(hwnd, incType, getEditText(hPayIncVal), val)) {
        return;
    }

    std::string label = getCurrentDateLabel() + " - Payroll Increment";
    if (!applyIncrement(emp, incType, val, label)) {
        MessageBoxW(hwnd, L"Failed to apply increment.", L"Error", MB_OK | MB_ICONERROR);
        return;
    }

    saveData(g_employees, g_employeeCount);
    populatePayrollForm(*emp);
    refreshPayrollList();
    updateStatusBar();
    MessageBoxW(hwnd, L"Salary increment applied and recorded in history.", L"Success", MB_OK | MB_ICONINFORMATION);
}

static void handleBulkOrIndividualIncrement(HWND hwnd) {
    int targetIdx = static_cast<int>(SendMessageW(hIncTarget, CB_GETCURSEL, 0, 0));
    bool isDeptBulk = (targetIdx == 1);

    int typeIdx = static_cast<int>(SendMessageW(hIncTypeCombo, CB_GETCURSEL, 0, 0));
    IncrementType incType = (typeIdx == 1) ? INC_FIXED_AMOUNT : INC_PERCENTAGE;

    double val = 0.0;
    if (!validateIncrementValue(hwnd, incType, getEditText(hIncValue), val)) {
        return;
    }

    std::string label = getEditText(hIncLabel);
    if (label.empty()) {
        label = getCurrentDateLabel() + " - Increment";
    }

    if (!isDeptBulk) {
        int id = 0;
        if (!parsePositiveInt(getEditText(hIncEmpId), id)) {
            MessageBoxW(hwnd, L"Please enter a valid Employee ID for individual increment.",
                        L"Validation Error", MB_OK | MB_ICONWARNING);
            return;
        }
        Employee* emp = searchEmployee(g_employees, g_employeeCount, id, "");
        if (emp == nullptr) {
            MessageBoxW(hwnd, L"Employee ID not found.", L"Not Found", MB_OK | MB_ICONERROR);
            return;
        }
        if (!applyIncrement(emp, incType, val, label)) {
            MessageBoxW(hwnd, L"Could not apply increment.", L"Error", MB_OK | MB_ICONERROR);
            return;
        }
        g_incHistoryFilterId = emp->id;
        saveData(g_employees, g_employeeCount);
        refreshIncrementHistoryList();
        refreshPayrollList();
        refreshEmployeeList("");
        updateStatusBar();

        std::string msg = "Increment applied to " + emp->name + ".\nNew Basic Salary: " +
                          formatCurrency(emp->basicSalary) + "\nNew Net Salary: " + formatCurrency(emp->netSalary);
        MessageBoxW(hwnd, toWide(msg).c_str(), L"Increment Applied", MB_OK | MB_ICONINFORMATION);
    } else {
        int deptSel = static_cast<int>(SendMessageW(hIncDeptCombo, CB_GETCURSEL, 0, 0));
        int deptFilter = (deptSel <= 0) ? -1 : (deptSel - 1);

        int countApplied = applyDepartmentIncrement(g_employees, g_employeeCount, deptFilter, incType, val, label);
        if (countApplied == 0) {
            MessageBoxW(hwnd, L"No employees found in the selected department.", L"No Matches", MB_OK | MB_ICONWARNING);
            return;
        }

        g_incHistoryFilterId = -1;
        saveData(g_employees, g_employeeCount);
        refreshIncrementHistoryList();
        refreshPayrollList();
        refreshEmployeeList("");
        updateStatusBar();

        std::string deptLabel = (deptFilter == -1) ? "All Departments" : DEPT_NAMES[deptFilter];
        std::string msg = "Bulk increment applied to " + std::to_string(countApplied) +
                          " employee(s) in " + deptLabel + ".";
        MessageBoxW(hwnd, toWide(msg).c_str(), L"Bulk Increment Applied", MB_OK | MB_ICONINFORMATION);
    }
}

static void handlePromoteEmployee(HWND hwnd) {
    int id = 0;
    if (!parsePositiveInt(getEditText(hPayId), id)) {
        MessageBoxW(hwnd, L"Please select or enter a valid Employee ID.", L"Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }
    Employee* emp = searchEmployee(g_employees, g_employeeCount, id, "");
    if (emp == nullptr) {
        MessageBoxW(hwnd, L"Employee ID not found.", L"Not Found", MB_OK | MB_ICONERROR);
        return;
    }

    std::string newDesig = getEditText(hPayPromDesig);
    if (newDesig.empty()) {
        MessageBoxW(hwnd, L"Please enter a valid New Designation.", L"Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }

    double raise = 0.0;
    if (!parseDoubleValue(getEditText(hPayPromRaise), raise, true)) {
        MessageBoxW(hwnd, L"Promotion Raise must be a valid number (>= 0).", L"Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }

    promoteEmployee(emp, newDesig, raise);
    saveData(g_employees, g_employeeCount);
    populatePayrollForm(*emp);
    refreshPayrollList();
    updateStatusBar();
    MessageBoxW(hwnd, L"Employee promoted successfully.", L"Success", MB_OK | MB_ICONINFORMATION);
}

static bool displayPayslipForId(HWND hwnd, int empId, bool switchToReportsPage) {
    Employee* emp = searchEmployee(g_employees, g_employeeCount, empId, "");
    if (emp == nullptr) {
        MessageBoxW(hwnd, L"Employee ID not found.", L"Not Found", MB_OK | MB_ICONERROR);
        return false;
    }
    setEditText(hRepId, std::to_string(emp->id));
    setEditText(hRepOutput, generateSalarySlip(*emp));
    g_lastReportWasMonthly = false;
    if (switchToReportsPage) {
        switchPage(PAGE_REPORTS);
    }
    return true;
}

static void handleGeneratePayslip(HWND hwnd) {
    int empId = 0;
    if (!parsePositiveInt(getEditText(hRepId), empId)) {
        MessageBoxW(hwnd, L"Please enter or select a valid Employee ID.", L"Validation Error", MB_OK | MB_ICONWARNING);
        return;
    }
    displayPayslipForId(hwnd, empId, false);
}

static void handleExportPayslip(HWND hwnd) {
    std::string content = getRawEditText(hRepOutput);
    int empId = 0;
    Employee* emp = nullptr;
    if (parsePositiveInt(getEditText(hRepId), empId)) {
        emp = searchEmployee(g_employees, g_employeeCount, empId, "");
    }

    if (trimText(content).empty()) {
        if (emp != nullptr) {
            content = generateSalarySlip(*emp);
            setEditText(hRepOutput, content);
            g_lastReportWasMonthly = false;
        } else {
            MessageBoxW(hwnd, L"Please generate a Payslip or Monthly Report first (or enter a valid Employee ID).",
                        L"Nothing to Export", MB_OK | MB_ICONWARNING);
            return;
        }
    }

    std::string defaultName;
    if (!g_lastReportWasMonthly && emp != nullptr) {
        defaultName = "Payslip_" + std::to_string(emp->id) + "_" + sanitizeFilenamePart(emp->name) + ".txt";
    } else {
        defaultName = "Payroll_Report_" + getCurrentDateLabel() + ".txt";
    }

    wchar_t fileBuf[MAX_PATH] = {};
    std::wstring wDefault = toWide(defaultName);
    wcsncpy_s(fileBuf, wDefault.c_str(), _TRUNCATE);

    OPENFILENAMEW ofn = {};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hwnd;
    ofn.lpstrFilter = L"Text Files (*.txt)\0*.txt\0All Files (*.*)\0*.*\0";
    ofn.lpstrFile = fileBuf;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrDefExt = L"txt";
    ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST;

    if (!GetSaveFileNameW(&ofn)) {
        return;
    }

    if (!exportTextFile(fileBuf, content)) {
        MessageBoxW(hwnd, L"Failed to write the .txt file. Check file path permissions.",
                    L"Export Error", MB_OK | MB_ICONERROR);
        return;
    }

    std::wstring msg = L"Exported successfully to:\n" + std::wstring(fileBuf);
    MessageBoxW(hwnd, msg.c_str(), L"Export Complete", MB_OK | MB_ICONINFORMATION);
}

static void handleListSelection(NMHDR* nmhdr) {
    if (nmhdr->code != LVN_ITEMCHANGED) return;
    NMLISTVIEW* pnmv = reinterpret_cast<NMLISTVIEW*>(nmhdr);
    if ((pnmv->uNewState & LVIS_SELECTED) == 0) return;

    int id = getSelectedRowId(nmhdr->hwndFrom);
    Employee* emp = searchEmployee(g_employees, g_employeeCount, id, "");
    if (emp == nullptr) return;

    setEditText(hRepId, std::to_string(emp->id));
    setEditText(hIncEmpId, std::to_string(emp->id));

    if (nmhdr->hwndFrom == hEmpList) {
        g_selectedEmpId = emp->id;
        setEditText(hEmpId, std::to_string(emp->id));
        setEditText(hEmpName, emp->name);
        setEditText(hEmpContact, emp->contact);
        SendMessageW(hEmpDept, CB_SETCURSEL, static_cast<WPARAM>(emp->department), 0);
        setEditText(hEmpDesig, emp->designation);
        setEditText(hEmpBasic, formatPlainDecimal(emp->basicSalary));
        setEditText(hEmpAllowPct, formatPlainDecimal(emp->allowancePercent));
        setEditText(hEmpHouseAllow, formatPlainDecimal(emp->houseAllowance));
        setEditText(hEmpDeductPct, formatPlainDecimal(emp->deductionPercent));
        setEditText(hEmpOtherDeduct, formatPlainDecimal(emp->otherDeductions));
    } else if (nmhdr->hwndFrom == hAttList) {
        setEditText(hAttId, std::to_string(emp->id));
        setEditText(hAttPresent, std::to_string(emp->presentDays));
        setEditText(hAttAbsent, std::to_string(emp->absentDays));
    } else if (nmhdr->hwndFrom == hPayList) {
        populatePayrollForm(*emp);
    }
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_CREATE:
        loadData(g_employees, g_employeeCount);
        createUI(hwnd);
        clearEmployeeForm();
        switchPage(PAGE_EMPLOYEES);
        return 0;

    case WM_COMMAND: {
        int id = LOWORD(wParam);
        int code = HIWORD(wParam);

        if (id == ID_NAV_EMPLOYEES) switchPage(PAGE_EMPLOYEES);
        else if (id == ID_NAV_DEPARTMENTS) switchPage(PAGE_DEPARTMENTS);
        else if (id == ID_NAV_ATTENDANCE) switchPage(PAGE_ATTENDANCE);
        else if (id == ID_NAV_PAYROLL) switchPage(PAGE_PAYROLL);
        else if (id == ID_NAV_INCREMENTS) switchPage(PAGE_INCREMENTS);
        else if (id == ID_NAV_REPORTS) switchPage(PAGE_REPORTS);
        else if (id == ID_SIDE_SAVE_BTN) {
            if (saveData(g_employees, g_employeeCount)) {
                updateStatusBar();
                MessageBoxW(hwnd, L"All employee records and increment history saved to CSV.", L"Saved", MB_OK | MB_ICONINFORMATION);
            } else {
                MessageBoxW(hwnd, L"Could not save CSV data files.", L"Save Error", MB_OK | MB_ICONERROR);
            }
        } else if (id == ID_SIDE_RELOAD_BTN) {
            loadData(g_employees, g_employeeCount);
            clearEmployeeForm();
            switchPage(g_currentPage);
            MessageBoxW(hwnd, L"Data reloaded from local storage.", L"Reloaded", MB_OK | MB_ICONINFORMATION);
        } else if (id == ID_EMP_ADD_BTN) handleAddEmployee(hwnd);
        else if (id == ID_EMP_UPDATE_BTN) handleUpdateEmployee(hwnd);
        else if (id == ID_EMP_DEL_BTN) handleDeleteEmployee(hwnd);
        else if (id == ID_EMP_CLEAR_BTN) clearEmployeeForm();
        else if (id == ID_EMP_SLIP_BTN) {
            int empId = g_selectedEmpId;
            if (empId <= 0) parsePositiveInt(getEditText(hEmpId), empId);
            if (empId <= 0) {
                MessageBoxW(hwnd, L"Select an employee from the list first.", L"No Selection", MB_OK | MB_ICONWARNING);
            } else {
                displayPayslipForId(hwnd, empId, true);
            }
        } else if (id == ID_EMP_HIST_BTN) {
            int empId = g_selectedEmpId;
            if (empId <= 0) parsePositiveInt(getEditText(hEmpId), empId);
            g_incHistoryFilterId = (empId > 0) ? empId : -1;
            if (empId > 0) setEditText(hIncEmpId, std::to_string(empId));
            switchPage(PAGE_INCREMENTS);
        } else if (id == ID_EMP_SEARCH_BTN) refreshEmployeeList(getEditText(hEmpSearch));
        else if (id == ID_EMP_SHOWALL_BTN) {
            setEditText(hEmpSearch, "");
            refreshEmployeeList("");
        } else if (id == ID_DEPT_FILTER_BTN || (id == ID_DEPT_COMBO && code == CBN_SELCHANGE)) {
            refreshDepartmentList();
        } else if (id == ID_ATT_SAVE_BTN) {
            handleSaveAttendance(hwnd);
        } else if (id == ID_PAY_CALC_BTN) {
            handleCalculatePayroll(hwnd);
        } else if (id == ID_PAY_SLIP_BTN) {
            int empId = 0;
            if (!parsePositiveInt(getEditText(hPayId), empId)) {
                MessageBoxW(hwnd, L"Select an employee from the list or enter an Employee ID.", L"No Selection", MB_OK | MB_ICONWARNING);
            } else {
                displayPayslipForId(hwnd, empId, true);
            }
        } else if (id == ID_PAY_INC_BTN) {
            handleQuickPayrollIncrement(hwnd);
        } else if (id == ID_PAY_HIST_BTN) {
            int empId = 0;
            if (parsePositiveInt(getEditText(hPayId), empId)) {
                g_incHistoryFilterId = empId;
                setEditText(hIncEmpId, std::to_string(empId));
            } else {
                g_incHistoryFilterId = -1;
            }
            switchPage(PAGE_INCREMENTS);
        } else if (id == ID_PAY_PROM_BTN) {
            handlePromoteEmployee(hwnd);
        } else if (id == ID_INC_TARGET && code == CBN_SELCHANGE) {
            updateIncrementTargetUi();
        } else if (id == ID_INC_APPLY_BTN) {
            handleBulkOrIndividualIncrement(hwnd);
        } else if (id == ID_INC_FILTER_BTN) {
            int empId = 0;
            if (!parsePositiveInt(getEditText(hIncEmpId), empId)) {
                MessageBoxW(hwnd, L"Enter a valid Employee ID to filter history.", L"Validation Error", MB_OK | MB_ICONWARNING);
            } else {
                g_incHistoryFilterId = empId;
                refreshIncrementHistoryList();
            }
        } else if (id == ID_INC_SHOWALL_BTN) {
            g_incHistoryFilterId = -1;
            refreshIncrementHistoryList();
        } else if (id == ID_REP_SLIP_BTN) {
            handleGeneratePayslip(hwnd);
        } else if (id == ID_REP_EXPORT_BTN) {
            handleExportPayslip(hwnd);
        } else if (id == ID_REP_MONTHLY_BTN) {
            double tBasic = 0.0, tGross = 0.0, tTax = 0.0, tNet = 0.0;
            setEditText(hRepOutput, displayReports(g_employees, g_employeeCount, tBasic, tGross, tTax, tNet));
            g_lastReportWasMonthly = true;
        }
        return 0;
    }

    case WM_NOTIFY:
        handleListSelection(reinterpret_cast<NMHDR*>(lParam));
        return 0;

    case WM_CLOSE:
        saveData(g_employees, g_employeeCount);
        DestroyWindow(hwnd);
        return 0;

    case WM_DESTROY:
        DeleteObject(g_fontRegular);
        DeleteObject(g_fontBold);
        DeleteObject(g_fontTitle);
        DeleteObject(g_fontMono);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow) {
    INITCOMMONCONTROLSEX icex = {};
    icex.dwSize = sizeof(icex);
    icex.dwICC = ICC_LISTVIEW_CLASSES;
    InitCommonControlsEx(&icex);

    const wchar_t CLASS_NAME[] = L"PayrollSystemWindow";
    WNDCLASSW wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
    RegisterClassW(&wc);

    int winW = 1200;
    int winH = 710;
    int screenX = (GetSystemMetrics(SM_CXSCREEN) - winW) / 2;
    int screenY = (GetSystemMetrics(SM_CYSCREEN) - winH) / 2;
    if (screenX < 0) screenX = 0;
    if (screenY < 0) screenY = 0;

    HWND hwnd = CreateWindowExW(
        0, CLASS_NAME, L"Educational Institute Payroll Management System",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        screenX, screenY, winW, winH,
        nullptr, nullptr, hInstance, nullptr);

    if (hwnd == nullptr) {
        return 0;
    }

    ShowWindow(hwnd, nCmdShow);

    MSG msg = {};
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        if (!IsDialogMessageW(hwnd, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    return 0;
}
