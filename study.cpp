#include "study.h"
#include <sstream>

// Time类实现
Time::Time() : hour(0), minute(0) {}

Time::Time(int h, int m) : hour(h), minute(m) {}

std::string Time::show() const {
    std::ostringstream oss;
    oss << (hour < 10 ? "0" : "") << hour << ":"
        << (minute < 10 ? "0" : "") << minute;
    return oss.str();
}

int Time::toMinutes() const {
    return hour * 60 + minute;
}

// StudySession类实现
StudySession::StudySession(int id_, std::string name_, SeatType s, Time st)
    : id(id_), name(name_), seat(s), start(st), finished(false)
{
}

bool StudySession::finish(Time endTime) {
    if (finished) return false;
    int sMin = start.toMinutes();
    int eMin = endTime.toMinutes();
    if (eMin <= sMin) return false;
    end = endTime;
    finished = true;
    return true;
}

bool StudySession::isFinished() const {
    return finished;
}

int StudySession::durationMinutes() const {
    if (!finished) return 0;
    return end.toMinutes() - start.toMinutes();
}

int StudySession::feeYuan() const {
    int dur = durationMinutes();
    if (dur <= 0) return 0;
    int unitPrice = (seat == STANDARD) ? 2 : 3;
    int segments = (dur + 29) / 30;
    return segments * unitPrice;
}

std::string StudySession::show() const {
    std::ostringstream oss;
    if (finished) {
        oss << "id:" << id << " 姓名:" << name
            << " 时长:" << durationMinutes() << "min 费用:" << feeYuan() << "元";
    }
    else {
        oss << "id:" << id << " 姓名:" << name << " 使用中未结束";
    }
    std::string str = oss.str();
    std::cout << str << "\n";
    return str;
}

void StudySession::setName(const std::string& n) {
    name = n;
}

std::string StudySession::getName() const {
    return name;
}

int StudySession::getId() const {
    return id;
}