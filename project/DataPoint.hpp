#pragma once
#include <vector>

class DataPoint {
public:
    std::vector<int> values;
    int index;
    int startTime;
    int endTime;

    DataPoint(const std::vector<int>& vals, int idx, int start, int end)
        : values(vals), index(idx), startTime(start), endTime(end) {}

    bool dominates(const DataPoint& other) const {
        bool betterInOne = false;
        for (size_t i = 0; i < values.size(); ++i) {
            if (values[i] > other.values[i]) return false;
            if (values[i] < other.values[i]) betterInOne = true;
        }
        return betterInOne;
    }

    bool isActive(int step) const {
        return step >= startTime && step <= endTime;
    }
};
