#include "extension.h"
#include <vector>
#include <iostream>

// 按编号查找记录
StudySession* findById(StudySession* a, int n, int targetId) {
    for (int i = 0; i < n; ++i) {
        if (a[i].getId() == targetId) {
            return &a[i];
        }
    }
    return nullptr;
}

// 统计已结束记录数
int countFinished(const StudySession* a, int n) {
    int cnt = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i].isFinished()) {
            cnt++;
        }
    }
    return cnt;
}

// 统计总费用
int totalFee(const StudySession* a, int n) {
    int sum = 0;
    for (int i = 0; i < n; ++i) {
        sum += a[i].feeYuan();
    }
    return sum;
}

// 拓展A：vector容器实现
void runVectorExtension() {
    std::cout << "\n===== Extension A: vector Test =====\n";
    std::vector<StudySession> vec;

    // push_back添加4条记录
    vec.push_back(StudySession(501, "Wang", STANDARD, Time(14, 0)));
    vec.push_back(StudySession(502, "Zhao", QUIET, Time(15, 10)));
    vec.push_back(StudySession(503, "Liu Hua", STANDARD, Time(16, 0)));
    vec.push_back(StudySession(504, "Sun", QUIET, Time(17, 20)));

    // 结算部分记录
    vec[0].finish(Time(14, 55));
    vec[1].finish(Time(16, 45));
    vec[3].finish(Time(18, 0));

    // 显示全部记录
    std::cout << "All vector records:\n";
    for (size_t i = 0; i < vec.size(); ++i) {
        vec[i].show();
    }

    // 统计
    int vecFinished = 0;
    int vecTotal = 0;
    for (const auto& s : vec) {
        if (s.isFinished()) vecFinished++;
        vecTotal += s.feeYuan();
    }
    std::cout << "Finished: " << vecFinished << " records, Total fee: " << vecTotal << " yuan\n";

    // 查找测试
    StudySession* p = findById(vec.data(), vec.size(), 503);
    if (p != nullptr) {
        std::cout << "Found 503: ";
        p->show();
    }
    else {
        std::cout << "503 not found\n";
    }
}