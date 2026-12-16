#pragma once
#ifndef STUDY_H
#define STUDY_H
#include <iostream>
#include <string>

enum SeatType {
    STANDARD,
    QUIET
};

class Time {
private:
    int hour;
    int minute;
public:
    Time();
    Time(int h, int m);
    std::string show() const;
    int toMinutes() const;
};

class StudySession {
private:
    int id;
    std::string name;
    SeatType seat;
    Time start;
    Time end;
    bool finished;
public:
    StudySession(int id_, std::string name_, SeatType s, Time st);

    bool finish(Time endTime);
    bool isFinished() const;
    int durationMinutes() const;
    int feeYuan() const;
    std::string show() const;

    void setName(const std::string& n);
    std::string getName() const;
    int getId() const;
};

#endif