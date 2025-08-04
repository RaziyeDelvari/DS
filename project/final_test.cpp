#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include "BJRTree_test.cpp"
#include "BJRTeeNode_test.cpp"
#include "DataPoint_test.hpp"

int main() {
    // خواندن فایل setup
    std::ifstream setupFile("small.setup");
    int entries, dimensions, timeSteps, maxSkyline;

    if (!setupFile.is_open()) {
        std::cerr << "Cannot open setup file.\n";
        return 1;
    }

    setupFile >> entries >> dimensions >> timeSteps >> maxSkyline;
    setupFile.close();

    // تنظیم جهت بهینه‌سازی (فرض: همه ابعاد باید minimize شوند)
    std::vector<bool> isMinimize(dimensions, true);
    BJRTree tree(isMinimize);

    // خواندن فایل input
    std::ifstream inputFile("small.input");
    std::ofstream outputFile("output.txt");

    if (!inputFile.is_open()) {
        std::cerr << "Cannot open input file.\n";
        return 1;
    }

    if (!outputFile.is_open()) {
        std::cerr << "Cannot open output file.\n";
        return 1;
    }

    std::vector<DataPoint*> allPoints;
    int index = 0;

    while (!inputFile.eof()) {
        std::vector<int> values(dimensions);
        for (int i = 0; i < dimensions; ++i) {
            if (!(inputFile >> values[i])) {
                break;
            }
        }

        if (values.size() == dimensions) {
            allPoints.push_back(new DataPoint(values, index++));
        }
    }

    inputFile.close();

    // شروع زمان‌گیری
    auto start = std::chrono::high_resolution_clock::now();

    // Lazy Inject همه داده‌ها با عمق ثابت
    int maxDepth = 4;
    for (auto* point : allPoints) {
        BJRTreeNode* node = new BJRTreeNode(point);
        tree.lazyInject(tree.root, node, maxDepth, 0);
    }

    // محاسبه skyline
    std::vector<int> skyline = tree.getSkylineIndices();
    std::sort(skyline.begin(), skyline.end());

    // نوشتن خروجی مشابه refout
    for (int idx : skyline) {
        outputFile << idx << " ";
    }
    outputFile << "\n";

    outputFile.close();

    // محاسبه و ذخیره زمان اجرا
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;

    std::ofstream timeFile("time.txt");
    timeFile << "Elapsed time: " << elapsed.count() << " seconds\n";
    timeFile.close();

    return 0;
}
