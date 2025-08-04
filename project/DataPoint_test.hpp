#pragma once
#include <vector>
#include <stdexcept>

class DataPoint {
public:
    std::vector<int> values;
    int index;
    int startTime;
    int endTime;

    DataPoint(const std::vector<int>& vals, int idx /*int start, int end*/)
        : values(vals), index(idx), startTime(0), endTime(0) {}

    // نسخه ساده، برای حالت همه Minimize (برای سازگاری موقت)
    bool dominates(const DataPoint& other) const {
        if (values.size() != other.values.size())
            throw std::invalid_argument("Dimension mismatch");

        bool betterInOne = false;
        for (size_t i = 0; i < values.size(); ++i) {
            if (values[i] > other.values[i]) return false;
            if (values[i] < other.values[i]) betterInOne = true;
        }
        return betterInOne;
    }

    // نسخه کامل: با نوع بهینه‌سازی هر بعد
    bool dominates(const DataPoint& other, const std::vector<bool>& isMinimize) const {
        if (values.size() != other.values.size() || values.size() != isMinimize.size())
            throw std::invalid_argument("Dimension mismatch");

        bool betterInOne = false;
        for (size_t i = 0; i < values.size(); ++i) {
            if (isMinimize[i]) {
                if (values[i] > other.values[i]) return false;
                if (values[i] < other.values[i]) betterInOne = true;
            } else {
                if (values[i] < other.values[i]) return false;
                if (values[i] > other.values[i]) betterInOne = true;
            }
        }
        return betterInOne;
    }

    bool isActive(int step) const {
        return step >= startTime && step <= endTime;
    }
};
