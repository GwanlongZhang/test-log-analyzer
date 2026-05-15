#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <regex>
#include <map>
#include <algorithm>
#include <iomanip>
#include <ctime>

using namespace std;

struct TestResult {
    string testName;
    string status;
    double duration;
};

class TestLogAnalyzer {
private:
    vector<TestResult> results;
    string logFile;

    map<string, int> statusCount;
    double totalTime;
    double avgTime;
    double maxTime;
    double minTime;

public:
    TestLogAnalyzer(const string& filename) : logFile(filename), totalTime(0), avgTime(0), maxTime(0), minTime(999999) {}

    bool parseLog() {
        ifstream file(logFile);
        if (!file.is_open()) {
            cerr << "无法打开文件: " << logFile << endl;
            return false;
        }

        string line;
        vector<regex> patterns = {
            regex(R"((\w+)\s+\[(PASS|FAIL|ERROR)\]\s+(\d+\.?\d*)s)"),
            regex(R"((\w+):\s+(PASS|FAIL|ERROR)\s+\((\d+\.?\d*)s\))"),
            regex(R"(Test:\s+(\w+)\s+Status:\s+(PASS|FAIL|ERROR)\s+Time:\s+(\d+\.?\d*)s)")
        };

        while (getline(file, line)) {
            for (const auto& pattern : patterns) {
                smatch match;
                if (regex_search(line, match, pattern)) {
                    TestResult result;
                    result.testName = match[1];
                    result.status = match[2];
                    result.duration = stod(match[3]);
                    results.push_back(result);
                    break;
                }
            }
        }

        file.close();

        if (results.empty()) {
            cout << "警告：未能解析任何测试结果" << endl;
            return false;
        }

        return true;
    }

    void calculateStatistics() {
        if (results.empty()) return;

        statusCount["PASS"] = 0;
        statusCount["FAIL"] = 0;
        statusCount["ERROR"] = 0;

        totalTime = 0;
        maxTime = 0;
        minTime = results[0].duration;

        for (const auto& result : results) {
            statusCount[result.status]++;
            totalTime += result.duration;
            maxTime = max(maxTime, result.duration);
            minTime = min(minTime, result.duration);
        }

        avgTime = totalTime / results.size();
    }

    void printStatistics() {
        int total = results.size();
        int passed = statusCount["PASS"];
        int failed = statusCount["FAIL"];
        int errors = statusCount["ERROR"];

        cout << "\n" << string(80, '=') << endl;
        cout << "测试统计报告" << endl;
        cout << string(80, '=') << endl;

        cout << "\n基本统计:" << endl;
        cout << "  总测试数: " << total << endl;
        cout << "  通过: " << passed << " (" << fixed << setprecision(1)
             << (passed * 100.0 / total) << "%)" << endl;
        cout << "  失败: " << failed << " (" << fixed << setprecision(1)
             << (failed * 100.0 / total) << "%)" << endl;
        cout << "  错误: " << errors << " (" << fixed << setprecision(1)
             << (errors * 100.0 / total) << "%)" << endl;

        cout << "\n时间统计:" << endl;
        cout << "  总耗时: " << fixed << setprecision(2) << totalTime << "s" << endl;
        cout << "  平均耗时: " << fixed << setprecision(2) << avgTime << "s" << endl;
        cout << "  最长耗时: " << fixed << setprecision(2) << maxTime << "s" << endl;
        cout << "  最短耗时: " << fixed << setprecision(2) << minTime << "s" << endl;

        cout << string(80, '=') << endl;
    }

    void printFailedTests() {
        vector<TestResult> failed;
        for (const auto& result : results) {
            if (result.status == "FAIL" || result.status == "ERROR") {
                failed.push_back(result);
            }
        }

        if (failed.empty()) {
            cout << "\n所有测试通过！" << endl;
            return;
        }

        cout << "\n失败的测试 (" << failed.size() << "):" << endl;
        cout << string(80, '-') << endl;
        cout << left << setw(35) << "测试名称"
             << setw(10) << "状态"
             << setw(10) << "耗时" << endl;
        cout << string(80, '-') << endl;

        for (const auto& result : failed) {
            cout << left << setw(35) << result.testName
                 << setw(10) << result.status
                 << fixed << setprecision(2) << result.duration << "s" << endl;
        }
    }

    void printSlowestTests(int n = 5) {
        vector<TestResult> sorted = results;
        sort(sorted.begin(), sorted.end(),
             [](const TestResult& a, const TestResult& b) {
                 return a.duration > b.duration;
             });

        int count = min(n, (int)sorted.size());

        cout << "\n耗时最长的测试 (Top " << count << "):" << endl;
        cout << string(80, '-') << endl;
        cout << left << setw(35) << "测试名称"
             << setw(10) << "状态"
             << setw(10) << "耗时" << endl;
        cout << string(80, '-') << endl;

        for (int i = 0; i < count; i++) {
            cout << left << setw(35) << sorted[i].testName
                 << setw(10) << sorted[i].status
                 << fixed << setprecision(2) << sorted[i].duration << "s" << endl;
        }
    }

    void generateTextReport(const string& outputFile) {
        ofstream file(outputFile);
        if (!file.is_open()) {
            cerr << "无法创建报告文件" << endl;
            return;
        }

        int total = results.size();
        int passed = statusCount["PASS"];
        int failedCount = statusCount["FAIL"];
        int errors = statusCount["ERROR"];

        time_t now = time(0);
        char* dt = ctime(&now);

        file << "========================================" << endl;
        file << "         测试分析报告" << endl;
        file << "========================================" << endl;
        file << "生成时间: " << dt << endl;
        file << "日志文件: " << logFile << endl;
        file << endl;

        file << "基本统计:" << endl;
        file << "  总测试数: " << total << endl;
        file << "  通过: " << passed << " (" << fixed << setprecision(1)
             << (passed * 100.0 / total) << "%)" << endl;
        file << "  失败: " << failedCount << " (" << fixed << setprecision(1)
             << (failedCount * 100.0 / total) << "%)" << endl;
        file << "  错误: " << errors << " (" << fixed << setprecision(1)
             << (errors * 100.0 / total) << "%)" << endl;
        file << endl;

        file << "时间统计:" << endl;
        file << "  总耗时: " << fixed << setprecision(2) << totalTime << "s" << endl;
        file << "  平均耗时: " << fixed << setprecision(2) << avgTime << "s" << endl;
        file << "  最长耗时: " << fixed << setprecision(2) << maxTime << "s" << endl;
        file << "  最短耗时: " << fixed << setprecision(2) << minTime << "s" << endl;
        file << endl;

        vector<TestResult> failed;
        for (const auto& result : results) {
            if (result.status == "FAIL" || result.status == "ERROR") {
                failed.push_back(result);
            }
        }

        if (!failed.empty()) {
            file << "失败的测试 (" << failed.size() << "):" << endl;
            file << "----------------------------------------" << endl;
            for (const auto& result : failed) {
                file << "  " << result.testName << " [" << result.status << "] "
                     << fixed << setprecision(2) << result.duration << "s" << endl;
            }
            file << endl;
        }

        vector<TestResult> sorted = results;
        sort(sorted.begin(), sorted.end(),
             [](const TestResult& a, const TestResult& b) {
                 return a.duration > b.duration;
             });

        file << "耗时最长的测试 (Top 5):" << endl;
        file << "----------------------------------------" << endl;
        for (int i = 0; i < min(5, (int)sorted.size()); i++) {
            file << "  " << sorted[i].testName << " [" << sorted[i].status << "] "
                 << fixed << setprecision(2) << sorted[i].duration << "s" << endl;
        }

        file << endl;
        file << "========================================" << endl;
        file << "           报告结束" << endl;
        file << "========================================" << endl;

        file.close();
        cout << "\n报告已生成: " << outputFile << endl;
    }

    void exportToCSV(const string& filename) {
        ofstream file(filename);
        if (!file.is_open()) {
            cerr << "无法创建CSV文件" << endl;
            return;
        }

        file << "测试名称,状态,耗时(秒)" << endl;
        for (const auto& result : results) {
            file << result.testName << ","
                 << result.status << ","
                 << fixed << setprecision(2) << result.duration << endl;
        }

        file.close();
        cout << "数据已导出到: " << filename << endl;
    }
};

void printUsage(const char* programName) {
    cout << "用法: " << programName << " <日志文件> [选项]" << endl;
    cout << "\n选项:" << endl;
    cout << "  -o <文件>    生成文本报告到指定文件" << endl;
    cout << "  -c <文件>    导出数据到CSV文件" << endl;
    cout << "  -h           显示帮助信息" << endl;
    cout << "\n示例:" << endl;
    cout << "  " << programName << " test.log" << endl;
    cout << "  " << programName << " test.log -o report.txt" << endl;
    cout << "  " << programName << " test.log -o report.txt -c data.csv" << endl;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }

    string logFile = argv[1];
    string reportFile = "";
    string csvFile = "";

    for (int i = 2; i < argc; i++) {
        string arg = argv[i];
        if (arg == "-h") {
            printUsage(argv[0]);
            return 0;
        } else if (arg == "-o" && i + 1 < argc) {
            reportFile = argv[++i];
        } else if (arg == "-c" && i + 1 < argc) {
            csvFile = argv[++i];
        }
    }

    cout << "正在分析日志文件: " << logFile << endl;

    TestLogAnalyzer analyzer(logFile);

    if (!analyzer.parseLog()) {
        return 1;
    }

    analyzer.calculateStatistics();
    analyzer.printStatistics();
    analyzer.printFailedTests();
    analyzer.printSlowestTests();

    if (!reportFile.empty()) {
        analyzer.generateTextReport(reportFile);
    }

    if (!csvFile.empty()) {
        analyzer.exportToCSV(csvFile);
    }

    return 0;
}
