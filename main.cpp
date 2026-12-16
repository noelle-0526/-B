// main.cpp - Study Room Billing System (Chapter 6 Extension)
#include "study.h"
#include "extension.h"
#include <vector>

static void check(const char* name, bool ok) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << "\n";
}

int main() {
    // Test 1: Default Time; Time(8,10)
    Time t0;
    Time t1(8, 10);
    std::cout << "Test 1: " << t0.show() << " / " << t0.toMinutes() << " min; "
        << t1.show() << " / " << t1.toMinutes() << " min\n";
    check("Test1: Default 00:00 / 0 min", t0.show() == "00:00" && t0.toMinutes() == 0);
    check("Test1: 08:10 / 490 min", t1.show() == "08:10" && t1.toMinutes() == 490);

    // Test 2: New session not finished
    StudySession fresh(1, "Test", STANDARD, Time(8, 0));
    check("Test2: Unfinished: false, 0 min, 0 yuan",
        !fresh.isFinished() && fresh.durationMinutes() == 0 && fresh.feeYuan() == 0);

    // Test 3: Standard 55min; Quiet 91min
    StudySession s55(2, "Jia", STANDARD, Time(0, 0));
    s55.finish(Time(0, 55));
    StudySession q91(3, "Yi", QUIET, Time(0, 0));
    q91.finish(Time(1, 31));
    check("Test3: Standard 55min = 4 yuan", s55.feeYuan() == 4 && s55.durationMinutes() == 55);
    check("Test3: Quiet 91min = 12 yuan", q91.feeYuan() == 12 && q91.durationMinutes() == 91);

    // Test 4: Standard 30min; 31min
    StudySession s30(4, "Bing", STANDARD, Time(0, 0));
    s30.finish(Time(0, 30));
    StudySession s31(5, "Ding", STANDARD, Time(0, 0));
    s31.finish(Time(0, 31));
    check("Test4: Standard 30min = 2 yuan", s30.feeYuan() == 2);
    check("Test4: Standard 31min = 4 yuan", s31.feeYuan() == 4);

    // Test 5: End time <= start time; then valid end time
    StudySession t5(6, "Wu", STANDARD, Time(10, 0));
    bool r5a = t5.finish(Time(10, 0));
    bool r5b = t5.finish(Time(9, 30));
    bool r5c = t5.finish(Time(10, 30));
    check("Test5: First two false, valid end true", !r5a && !r5b && r5c);

    // Test 6: Re-finish an already finished session
    StudySession t6(7, "Ji", STANDARD, Time(10, 0));
    t6.finish(Time(10, 30));
    int feeBefore = t6.feeYuan();
    std::string endBefore = t6.show();
    bool r6 = t6.finish(Time(11, 0));
    check("Test6: Re-finish false, fee and time unchanged",
        !r6 && t6.feeYuan() == feeBefore && t6.show() == endBefore);

    // ---------- Demo data array ----------
    StudySession records[] = {
        StudySession(101, "Zhang", STANDARD, Time(8, 10)),
        StudySession(202, "Li", QUIET, Time(9, 0)),
        StudySession(303, "Chen Ming", STANDARD, Time(10, 0))
    };
    int n = 3;
    records[1].finish(Time(10, 31));

    // Test 7: Find first, last, missing id
    StudySession* p101 = findById(records, n, 101);
    StudySession* p303 = findById(records, n, 303);
    StudySession* p999 = findById(records, n, 999);
    check("Test7: 101 returns first address", p101 == &records[0]);
    check("Test7: 303 returns last address", p303 == &records[2]);
    check("Test7: 999 returns nullptr", p999 == nullptr);

    // Test 10: Copy unfinished 101 as backup
    StudySession backup = records[0];

    // Test 8: Settle via pointer to 101
    StudySession* p = findById(records, n, 101);
    bool r8 = (p != nullptr) && p->finish(Time(9, 5));
    check("Test8: records[0] finished, others unchanged",
        r8 && records[0].isFinished() && records[0].feeYuan() == 4 &&
        records[1].isFinished() && records[1].feeYuan() == 12 &&
        !records[2].isFinished() && records[2].feeYuan() == 0);

    // Settle backup independently
    backup.finish(Time(8, 40));
    check("Test10: Original 4 yuan, backup 2 yuan, independent",
        records[0].feeYuan() == 4 && backup.feeYuan() == 2 &&
        records[0].durationMinutes() == 55 && backup.durationMinutes() == 30);

    // Test 9: Summary; n=0 edge case
    int finished = countFinished(records, n);
    int total = totalFee(records, n);
    check("Test9: 2 finished, total 16 yuan", finished == 2 && total == 16);
    check("Test9: n=0 returns 0",
        countFinished(records, 0) == 0 && totalFee(records, 0) == 0 &&
        findById(records, 0, 101) == nullptr);

    // Test 11: Name with space
    StudySession t11(8, "Placeholder", STANDARD, Time(8, 0));
    t11.setName("Chen Ming");
    check("Test11: Name with space preserved",
        t11.getName() == "Chen Ming" && t11.getName().find(' ') != std::string::npos);
    std::cout << "Test11 output: ";
    t11.show();

    // ---------- All records summary ----------
    std::cout << "\n===== All Records =====\n";
    for (int i = 0; i < n; ++i) records[i].show();
    std::cout << "Finished: " << finished << ", Active: " << (n - finished)
        << ", Total fee: " << total << " yuan\n";

    std::cout << "backup (independent, not in array): ";
    backup.show();

    // ---------- Extension A: vector ----------
    runVectorExtension();
    return 0;
}