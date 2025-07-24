#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <memory>
#include "BJRTree.hpp"
#include "DataPoint.hpp"
#include "BJRTreeNode.hpp"

int main() {
    std::ifstream infile("small.setup");
    if (!infile.is_open()) {
        std::cerr << "❌ Cannot open input file.\n";
        return 1;
    }

    std::vector<std::unique_ptr<DataPoint>> allPoints;
    int maxStep = 0;
    int dimensions = -1;  // بعداً از اولین خط استخراج می‌شه

    std::string line;
    while (std::getline(infile, line)) {
        std::istringstream iss(line);
        std::vector<int> tokens;
        int num;
        while (iss >> num) tokens.push_back(num);

        if (tokens.size() < 4) {
            std::cerr << "⚠️ Invalid line (too short): " << line << "\n";
            continue;
        }

        // کشف dimensions از خط اول
        if (dimensions == -1) {
            dimensions = tokens.size() - 3;  // index + values + start + end = total
            std::cout << "📐 Detected dimensions: " << dimensions << "\n";
        }

        if ((int)tokens.size() != dimensions + 3) {
            std::cerr << "⚠️ Line dimension mismatch: " << line << "\n";
            continue;
        }

        int index = tokens[0];
        std::vector<int> values(tokens.begin() + 1, tokens.begin() + 1 + dimensions);
        int startTime = tokens[tokens.size() - 2];
        int endTime = tokens[tokens.size() - 1];

        allPoints.emplace_back(new DataPoint(values, index, startTime, endTime));
        maxStep = std::max(maxStep, endTime);
    }

    infile.close();

    // ✅ BJR-tree و اجرای lazyInject
    BJRTree tree;
    int lazyDepth = 2;

    for (int step = 0; step <= maxStep; ++step) {
        std::cout << "\n⏱ Step " << step << ":\n";

        for (const auto& point : allPoints) {
            if (point->isActive(step)) {
                auto* node = new BJRTreeNode(point.get());
                tree.lazyInject(tree.root, node, lazyDepth);
            }
        }

        auto skyline = tree.getSkylineIndices();
        std::cout << "Skyline: ";
        for (int idx : skyline) std::cout << idx << " ";
        std::cout << "\n";
    }

    return 0;
}
